#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <time.h>
#include <stdlib.h>

#define HEIGHT 900
#define WIDTH 900
#define WINDOW_TITLE "Sudoku"
#define FONT_SIZE 200
#define COL_SIZE 9
#define ROW_SIZE 9
#define BUTTON_VALUE 0
#define DELAY 1000/600

/*
TODO LIST
-Melhorar o sorteador da dificuldade
-Tela de game over
-Fazer a janela ser redimensionável
*/



/*Estrutura responsável por conter os elementos básicos de um botão*/
typedef struct {
    SDL_Rect rect;
    int value;
    bool isVisible;
    bool isPressed;
    int ID;
    int row;
    int col;
    bool isWrong;

} Button;

/*Estrutura responsável por conter a localização dos botões e suas informações*/
typedef struct  {
    int colSize, rowSize;
    Button** buttons;
} LogicPanel;

/*Estrutura responsável por conter os elementos de renderização*/
typedef struct  {

    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    LogicPanel panel; 
} Game;

/*Dificuldades presentes no jogo*/
enum Difficulty {
    EASY = 45,
    MEDIUM  = 35,
    HARD = 25,
};



/*Função responsável por renderizar a tabela do sudoku*/
void renderGrid(SDL_Renderer* renderer, bool hasBackground);

/*Função responsável por renderizar os botões,caso a váriavel isVisible estiver false, o botão não será renderizado.*/
void renderButtons(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, SDL_Color fontColor, SDL_Color color, SDL_Color colorPressed);

/*Função  responsável por todas as extensões do SDL, em caso de falhas ela retorna true e em caso de sucesso ela retorna false */
bool initializeSDL(Game* game);

/*Funçaõ responsável por liberar toda a memória alocada e fecha o programa*/
void cleanup(Game* game, int exit_status);

/*Função responsável por inicializar o painel de botões com valores padrões*/
LogicPanel initPanel();

/*Função responsável por comunicar ao qual botão foi pressionado e mudar o isPressed */
int isPressed(int x, int y, LogicPanel* panel);

/*Função responsável por carregar a fonte em uma superfície, transformá-la em textura e mandar para o renderizador*/
void renderFont(SDL_Renderer* renderer, SDL_Rect rect, TTF_Font* font, SDL_Color color, int data);

/*Função responsável por gerar o padrão sudoku, o algoritmo funciona da seguinte maneira: Achar uma célula vázia , gerar um valor aleátório, e garantir que esse valor siga as regras do sudoku e utilizar recursão para resolver o resto da grid, caso a recursão dê errado, ele volta ao valor padrão "0" e tenta mais números.*/
bool solveGrid(LogicPanel* panel);

/*Garante que o valor siga as regras do sudoku*/
bool isValid(LogicPanel panel, int row, int col, int n);

/*Embaralha um array de nove números*/
void shuffleArray(int arr[9]);

/*Efeito gráfico para onde o usuário para o mouse o botão se torna escuro*/
void hoverEffect(LogicPanel panel, SDL_Renderer* renderer, TTF_Font *font, int x, int y, SDL_Color color, SDL_Color fontColor);

/*Função utilizada para revelar todos os quadrados*/
void revealGame(LogicPanel* panel);

/*Função utilizada para resetar o campo "isPressed" para false*/
void resetPressed(LogicPanel* panel);

/*Função que recebe o input do usuário e analisa se o valor está correto ou não no botão que está pressionado*/
int input(LogicPanel* panel, int n);

/*Função utilizada para renderizar um botão*/
void renderButton(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, Button button, SDL_Color fontColor, SDL_Color color, SDL_Color colorPressed);

/*Função que guarda o efeito de quando o usuário seleciona um bloco ele ilumina a coluna e fileira do bloco*/
void effectHighlightRowCol(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, int row, int col, SDL_Color fontColor, SDL_Color color);

/*Muda a cor do carácter quando selecionado*/
void EffecthighlightValues(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, Button button, SDL_Color color, SDL_Color fontColor);

/*Renderiza *quase* todos os efeitos, isso porque se eu colocar o hoverEffect dentro dessa função a tabela fica com flickering, vou resolver isso depois*/
void renderEffects(LogicPanel panel, SDL_Renderer* renderer, TTF_Font* font, SDL_Color fontColor, SDL_Color highlightRowColColor, SDL_Color highlightValueColor, SDL_Color wrongColor );

/*Na teoria para setar a dificuldade do jogo, "d" se trata da quantidade de quadrados que quer revelar aleatoriamente*/
void setDifficulty(LogicPanel *panel, int d);

void startGame(LogicPanel* panel);

void wrongEffect(LogicPanel panel, SDL_Renderer* renderer, SDL_Color color);


