#include "sudoku/sudoku.h"


SDL_Color Gray = {
    .r = 125,
    .g = 125,
    .b = 125,
    .a = SDL_ALPHA_OPAQUE,
};

SDL_Color SoftGray = {
    .r = 175,
    .g = 175,
    .b = 175,
    .a = SDL_ALPHA_OPAQUE,
};

SDL_Color Black = {
    .r = 0,
    .g = 0,
    .b = 0,
    .a = SDL_ALPHA_OPAQUE,
};
SDL_Color LightGray = {
    .r = 210,
    .g = 210,
    .b = 210,
    .a = SDL_ALPHA_OPAQUE,
};
SDL_Color LightRed = {
    .r = 232,
    .g = 0,
    .b = 0,
    .a = SDL_ALPHA_OPAQUE
};


int main(){

    srand(time(NULL));

    Game game = {
        .font = NULL,
        .window = NULL,
        .renderer = NULL,
    };

    if(initializeSDL(&game)){
        cleanup(&game,EXIT_FAILURE);
    }

    startGame(&game.panel);

    int try = 0;

    int key;

    while(true){

        SDL_Event event;

        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_QUIT: cleanup(&game, EXIT_SUCCESS);
                case SDL_MOUSEBUTTONDOWN: printf("Botão: %d pressionado!\n", isPressed(event.button.x, event.button.y, &game.panel));
                case SDL_KEYDOWN: key = event.key.keysym.scancode; switch(key){
                    case 25: revealGame(&game.panel); break;
                    case 21: startGame(&game.panel); break;
                    case 30:
                    case 31:
                    case 32:
                    case 33:
                    case 34:
                    case 35:
                    case 36:
                    case 37:
                    case 38: if(!input(&game.panel, key - 29)){
                        try++;
                    };
                    default: break;
                } break;
                case SDL_MOUSEMOTION: 
                default: break;
            }
            renderGrid(game.renderer, 1);
            renderButtons(game.panel, game.renderer, game.font, Black, LightGray, Gray);
            renderEffects(game.panel, game.renderer, game.font, Black, SoftGray, Gray, LightRed);
            wrongEffect(game.panel, game.renderer, LightRed);
            renderGrid(game.renderer, 0);
            hoverEffect(game.panel, game.renderer, game.font, event.motion.x, event.motion.y, Gray, Black);
            SDL_RenderPresent(game.renderer);
            SDL_Delay(DELAY);
        }
    }

    return 0;
}