#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>


typedef struct{
    char cell[9];
    char winner;
} Board;

typedef struct{
    Board board[9];
    int activeBoard;   
    char currplay;
} Game;



void Gamesetting(Game *game){
    //intialize the board and winner with void ' ' for now

    for(int i=0; i<9; i++){
        game->board[i].winner = ' ';//no winner for now

        for(int j=0; j<9; j++){
            game->board[i].cell[j]= ' ';//so we can fill each sell with void
        }
    }

    game->activeBoard = -1; //first user can choose any one
    game->currplay = 'X'; // to be polished
}

void displayBoard(Board *b){
    for(int i=0; i<9; i++){
        if(b->cell[i] == ' '){
            printf("%d", i);
        }else {
            printf("%c", b->cell[i]);
        }
        
        if(i % 3 != 2)
            printf(" | ");
        else if(i != 8)
            printf("\n---------\n");
    }
    
}

void displayFullBoard(Game *game)
{
    for(int boardRow = 0; boardRow < 3; boardRow++)
    {
        for(int cellRow = 0; cellRow < 3; cellRow++)
        {
            for(int boardCol = 0; boardCol < 3; boardCol++)
            {
                int b = boardRow * 3 + boardCol;

                for(int cellCol = 0; cellCol < 3; cellCol++)
                {
                    int c = cellRow * 3 + cellCol;
                    if(game->board[b].cell[c] == ' '){
                        printf(" %d ", c);
                    }else{
                        printf(" %c ", game->board[b].cell[c]);
                    }
                }

                if(boardCol != 2)
                    printf("||");
            }

            printf("\n");
        }

        if(boardRow != 2)
            printf("===============================\n");
    }
}

int Roundstarter(){
    int start = (rand() % 2)+ 1;
    if (start == 1){
        printf("Computer goes first\n");
        return 1;
    }else {
        printf("You go first\n");
        return -1;
    }
}

char checkWinner(char board[]) {
    
    int wins[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // rows
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // columns
        {0, 4, 8}, {2, 4, 6}             // diagonals
    };

    for (int i = 0; i < 8; i++) {
        if (board[wins[i][0]] != ' ' && 
            board[wins[i][0]] == board[wins[i][1]] && 
            board[wins[i][1]] == board[wins[i][2]]) {
            return board[wins[i][0]]; 
        }
    }


    for (int i = 0; i < 9; i++) {
        if (board[i] == ' '){
            return ' ';
        } 
    }

    return 'D'; // draw
}

void humanMove(Game *game){
    int pos ;
    int b;

    if( game->activeBoard == -1 ){
        
        do {
        printf("\nChoose board: ");
        scanf("%d", &b);
        }while (b < 0 || b > 8 || game->board[b].winner != ' ');

    } else {

        b = game->activeBoard;
        printf("\nYou must play in board %d\n", b);

    }
        do {
        printf("\nChoose cell: ");
        scanf("%d", &pos);
        }while (pos < 0 || pos > 8 || game->board[b].cell[pos] != ' ');

        game->board[b].cell[pos]= game->currplay;

        char result = checkWinner(game->board[b].cell);
        if (result != ' '){
            game->board[b].winner = result;
            printf("Board %d won by %c!\n", b, result);
        }

        game->activeBoard = pos; // next board --- chosen cell
        if (game ->board[pos].winner != ' '){
            game->activeBoard = -1; //no active board
        }
}

void ComputerMove(Game *game){
    int bchoice, pchoice;

    if( game->activeBoard == -1){
        do {
        bchoice = rand() % 9; 
        } while ( game->board[bchoice].winner != ' '); 

        printf("\nComputer Chose Board %d\n", bchoice);
    }else{
        bchoice = game->activeBoard;
        printf("\nComputer will play in board %d\n", bchoice);
    }

    do {
        pchoice = rand() % 9; 
    } while ( game->board[bchoice].cell[pchoice] != ' ');

    printf("Computer Chose cell %d\n", pchoice);
    game->board[bchoice].cell[pchoice] = game->currplay;
    
    char result = checkWinner(game->board[bchoice].cell);
    if (result != ' '){
        game->board[bchoice].winner = result;
        printf("Board %d won by %c!\n", bchoice, result);
    }

    game->activeBoard = pchoice; //next board --- chosen cell
    if (game->board[pchoice].winner != ' '){
        game->activeBoard = -1;
    }
}

char globalWinner(Game *game){
    char bigb[9];

    for(int i = 0; i<9; i++){
        bigb[i] = game->board[i].winner;

        
    }
    return checkWinner(bigb);
}



int main(){
    Game game;

    Gamesetting(&game);

    srand(time(NULL));

    int turn = Roundstarter();

    while(1){

        printf("\n\n\n");
        displayFullBoard(&game);

        if (turn == -1){
            humanMove(&game);
            
            //turn = 1; //switch to cp
        } else{
            printf("\n\nComputer is thinking...\n");
            for(int i=1 ; i<30 ; i++){
                printf("%c", 254);
                Sleep(100);

            }
            ComputerMove(&game);
            
            //turn = -1; //swithc to h
        }
          
        char gg = globalWinner(&game);

        if ( gg == 'X' || gg == 'O'){
            displayFullBoard(&game);
            printf("\n%c wins the game!\n", gg);
            break;
        } else if(gg == 'D') {
            displayFullBoard(&game);
            printf("\nIt is a draw\n");
            break;
        }

        game.currplay = (game.currplay == 'X') ? 'O' : 'X';
        turn = -turn; //switching instead of detailing 
        
    }


}