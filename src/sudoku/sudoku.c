#include "sudoku.h"

int isPressed(int x, int y, LogicPanel* panel){

    resetPressed(panel);
    for(int i = 0; i < panel->rowSize; i++){
        for(int j = 0; j < panel->colSize; j++){
            if(panel->buttons[i][j].rect.x >= x - 100 && panel->buttons[i][j].rect.y >= y - 100 ) {
                panel->buttons[i][j].isPressed = true;
                return panel->buttons[i][j].ID;
            }
        }
    }
}


bool initializeSDL(Game* game){

    if(SDL_Init(SDL_INIT_VIDEO) < 0){
        fprintf(stderr, "SDL Error: %s\n", SDL_GetError());
        return true;
    }

    if(TTF_Init() < 0){
        fprintf(stderr, "SDL Error: %s\n", SDL_GetError());
        return true;
    }


    game->window = SDL_CreateWindow(WINDOW_TITLE, 0, 0 , WIDTH, HEIGHT, 0);

    if(!game->window){
        fprintf(stderr, "SDL Error: %s\n", SDL_GetError());
        return true;
    }

    game->renderer = SDL_CreateRenderer(game->window, -1 , 0);

    if(!game->renderer){
        fprintf(stderr, "SDL Error: %s\n", SDL_GetError());
        return true;
    }

    game->font = TTF_OpenFont("assets/fonts/Arial.ttf", FONT_SIZE);

    if(game->font == NULL){
        fprintf(stderr, "SDL Error: %s\n", SDL_GetError());
        return true;
    }

    return false;
}

LogicPanel initPanel(){

    LogicPanel panel;

    int indexId = 0;

    panel.colSize = COL_SIZE;
    panel.rowSize = ROW_SIZE;
    panel.buttons = malloc( sizeof(Button*) * panel.rowSize);
    for(int i = 0; i < panel.colSize; i++){
        panel.buttons[i] = malloc(sizeof(Button) * panel.colSize);
    }
    
    for(int i = 0; i < panel.rowSize; i++){
        for(int j = 0; j < panel.colSize; j++){
            panel.buttons[i][j].isVisible = false;
            panel.buttons[i][j].rect.x = 100 * j;
            panel.buttons[i][j].rect.y = 100 * i;
            panel.buttons[i][j].rect.w = 100;
            panel.buttons[i][j].rect.h = 100;
            panel.buttons[i][j].isPressed = false;
            panel.buttons[i][j].value = 0;
            panel.buttons[i][j].ID = indexId;
            panel.buttons[i][j].row = i;
            panel.buttons[i][j].col = j;
            panel.buttons[i][j].isWrong = false;
            indexId++;
        }
    }
    return panel;
}

void cleanup(Game* game, int exit_status){

    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    SDL_Quit();
    TTF_Quit();
    exit(exit_status);
}

void renderFont(SDL_Renderer* renderer, SDL_Rect rect, TTF_Font* font, SDL_Color color, int data){

    char data_char = data + '0';
    SDL_Surface* value = TTF_RenderText_Solid(font, &data_char, color);
    SDL_Texture* value_texture = SDL_CreateTextureFromSurface(renderer, value);
    SDL_RenderCopy(renderer, value_texture, NULL, &rect);
    SDL_FreeSurface(value);
    SDL_DestroyTexture(value_texture);

}

void renderGrid(SDL_Renderer* renderer, bool hasBackground){

    SDL_Rect grid[4] = { {WIDTH/3 , 0, 10, HEIGHT}, {(WIDTH/3)*2 , 0, 10, HEIGHT}, {0, HEIGHT/3, WIDTH, 10}, {0, (HEIGHT/3)*2, WIDTH, 10} };
    SDL_Rect subGrid;

    if(hasBackground){
        SDL_SetRenderDrawColor(renderer, 232 , 232 , 232, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);
    }
    SDL_SetRenderDrawColor(renderer, 0, 0 , 0, SDL_ALPHA_OPAQUE);
    for(int i = 0; i < 4; i++){
        SDL_RenderFillRect(renderer, &grid[i]);
    }
    for(int i = 0; i < COL_SIZE; i++){
        subGrid.x = 100 * i;
        subGrid.y = 0;
        subGrid.w = 5,
        subGrid.h = HEIGHT;
        SDL_RenderFillRect(renderer, &subGrid);
    }

    for(int i = 0; i < ROW_SIZE; i++){
        subGrid.x = 0;
        subGrid.y = 100 * i;
        subGrid.w = HEIGHT,
        subGrid.h = 5;
        SDL_RenderFillRect(renderer, &subGrid);
    }
}

bool solveGrid(LogicPanel* panel){

    int row, col;
    bool found = false;

    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            if(panel->buttons[i][j].value == 0){
                row = i;
                col = j;
                found = true;
                break;
            }
        }
        if(found)
            break;
    }
    if(!found)
        return true;


    int nums[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9};

    shuffleArray(nums);

    for(int num = 0; num < 9; num++){
        if(isValid(*panel, row, col, nums[num])){
            panel->buttons[row][col].value = nums[num];

            if(solveGrid(panel)){
                return true;
            }

            panel->buttons[row][col].value = 0;
        }
    }
    return false;
}

bool isValid(LogicPanel panel, int row, int col, int num){

    for(int c = 0; c < 9; c++){
        if(panel.buttons[row][c].value == num){
            return false;
        }
    }
    for(int r = 0; r < 9; r++){
        if(panel.buttons[r][col].value == num){
            return false;
        }
    }

    int startRow = (row/3) * 3;
    int startCol = (col/3) * 3;

    for(int r = 0; r < 3; r++){
        for(int c = 0; c < 3; c++){
            if(panel.buttons[startRow + r][startCol + c].value == num){
                return false;
            }
        }
    }

    return true;
}

void shuffleArray(int arr[9]){

    int j;
    int temp;

    for(int i = 8; i > 0; i-- ){
        j = rand() % (i + 1);
        temp = arr[i];
        arr[j] = arr[i];
        arr[i] = temp; 
    }
}

void hoverEffect(LogicPanel panel, SDL_Renderer* renderer, TTF_Font *font, int x, int y, SDL_Color color, SDL_Color fontColor){

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, SDL_ALPHA_OPAQUE);
    for(int i = 0; i < panel.rowSize; i++){
        for(int j = 0; j < panel.colSize; j++){
            if(panel.buttons[i][j].rect.x >= x - 100 && panel.buttons[i][j].rect.y >= y - 100 ){

                if(x != 0 && y != 0){
                    SDL_RenderFillRect(renderer, &panel.buttons[i][j].rect);
                    if(panel.buttons[i][j].isVisible){
                        renderFont(renderer, panel.buttons[i][j].rect, font, fontColor, panel.buttons[i][j].value );
                    }
                }
                SDL_RenderPresent(renderer);
                return;
            }
        }
    }
}

void revealGame(LogicPanel* panel){
    
    for(int i = 0; i < panel->rowSize; i++){
        for(int j = 0; j < panel->colSize; j++){
            panel->buttons[i][j].isVisible = true;
        }
    }
    printf("Tudo revelado !\n");
}

void resetPressed(LogicPanel* panel){
    for(int i = 0; i < panel->rowSize; i++){
        for(int j = 0; j < panel->colSize; j++){
            panel->buttons[i][j].isPressed = false;
        }
    }
}

int input(LogicPanel* panel, int n){
    for(int i = 0; i < panel->rowSize; i++){
        for(int j = 0; j < panel->colSize; j++){
            if(panel->buttons[i][j].isPressed){
                if(n == panel->buttons[i][j].value){
                    panel->buttons[i][j].isVisible = true;
                    panel->buttons[i][j].isWrong = false;
                    return 1;
                } else {
                    if(!panel->buttons[i][j].isVisible){
                        panel->buttons[i][j].isWrong = true;
                    }
                }
            }
        }
    }
    return 0;
}

void renderButton(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, Button button, SDL_Color fontColor, SDL_Color color, SDL_Color colorPressed){

    SDL_SetRenderDrawColor(renderer, color.r, color.g , color.b, SDL_ALPHA_OPAQUE);
    if(button.isVisible){
        if(button.isPressed){
            SDL_SetRenderDrawColor(renderer, colorPressed.r, colorPressed.g, colorPressed.g, SDL_ALPHA_OPAQUE);
            SDL_RenderFillRect(renderer, &button.rect);
            renderFont(renderer, button.rect, font, fontColor, button.value );
        } else {
            SDL_RenderFillRect(renderer, &button.rect);
            renderFont(renderer, button.rect, font, fontColor, button.value );
        }
    } else {
        if(button.isPressed){
            SDL_SetRenderDrawColor(renderer, colorPressed.r, colorPressed.g, colorPressed.g, SDL_ALPHA_OPAQUE);
            SDL_RenderFillRect(renderer, &button.rect);
        }
    }
}

void renderButtons(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, SDL_Color fontColor, SDL_Color color, SDL_Color colorPressed){

    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            renderButton(panel, renderer, font, panel.buttons[i][j],  fontColor, color, colorPressed);
        }
    }
}

void effectHighlightRowCol(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, int row, int col, SDL_Color fontColor, SDL_Color color){
    for(int r = 0; r < panel.rowSize; r++){
        if(r == row){
            continue;
        }
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, SDL_ALPHA_OPAQUE);
        SDL_RenderFillRect(renderer, &panel.buttons[r][col].rect);
        if(panel.buttons[r][col].isVisible){
            renderFont(renderer, panel.buttons[r][col].rect, font, fontColor, panel.buttons[r][col].value );
        }
    }
    for(int c = 0; c < panel.rowSize; c++){
        if(c == col){
            continue;
        }
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, SDL_ALPHA_OPAQUE);
        SDL_RenderFillRect(renderer, &panel.buttons[row][c].rect);
        if(panel.buttons[row][c].isVisible){
            renderFont(renderer, panel.buttons[row][c].rect, font, fontColor, panel.buttons[row][c].value );
        }
    }
}

void EffecthighlightValues(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, Button button, SDL_Color color, SDL_Color fontColor){
    for(int i = 0; i < panel.colSize; i++){
        for(int j = 0; j < panel.rowSize; j++){
            if((panel.buttons[i][j].value == button.value) && panel.buttons[i][j].isVisible && !panel.buttons[i][j].isPressed){
                SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, SDL_ALPHA_OPAQUE );
                SDL_RenderFillRect(renderer, &panel.buttons[i][j].rect);
                renderFont(renderer, panel.buttons[i][j].rect, font, fontColor, panel.buttons[i][j].value);
            }
        }
    }
}

void renderEffects(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, SDL_Color fontColor, SDL_Color highlightRowColColor, SDL_Color highlightValueColor, SDL_Color wrongColor ){

    bool found = false;

    for(int i = 0; i < panel.colSize; i++){
        for(int j = 0; j < panel.rowSize; j++){
            if(panel.buttons[i][j].isVisible && panel.buttons[i][j].isPressed){
                effectHighlightRowCol(panel, renderer, font, panel.buttons[i][j].row, panel.buttons[i][j].col, fontColor, highlightRowColColor );
                EffecthighlightValues(panel, renderer, font, panel.buttons[i][j], highlightValueColor, fontColor);
                found = true;
                break;
            } else{
                if(panel.buttons[i][j].isPressed){
                    effectHighlightRowCol(panel, renderer, font, panel.buttons[i][j].row, panel.buttons[i][j].col, fontColor, highlightRowColColor );
                    found = true;
                    break;
                }
            }
        }
        if(found) break;
    }
}

void setDifficulty(LogicPanel *panel, int d){
    
    int count = 0;

    while(count < d){

        int r = rand() % 9;
        int c = rand() % 9;

        if(panel->buttons[r][c].isVisible == false){
            panel->buttons[r][c].isVisible = true;
            count++;
        }
    }
}

void startGame(LogicPanel* panel){
    *panel = initPanel();
    solveGrid(panel);
    setDifficulty(panel, HARD);
}

void wrongEffect(LogicPanel panel, SDL_Renderer* renderer, SDL_Color color){

    for(int i = 0; i < panel.rowSize; i++){
        for(int j = 0; j < panel.colSize; j++){
            if(panel.buttons[i][j].isWrong && !panel.buttons[i][j].isVisible ){
                SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
                SDL_RenderFillRect(renderer, &panel.buttons[i][j].rect);
            }
        }
    }
}

