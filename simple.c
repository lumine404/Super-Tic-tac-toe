#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void displayBoard(char board[]) {

    for(int i = 0; i < 9; i++) {

        if(board[i] == ' ')
            printf("%d", i);
        else
            printf("%c", board[i]);

        if(i % 3 != 2)
            printf(" | ");
        else if(i != 8)
            printf("\n---------\n");
    }

    printf("\n");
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

void humanMove(char board[], char hflag){
    int pos;
    do {
        printf("\nWhere? : ");
        scanf("%d", &pos);
    } while(pos < 0 || pos > 8 || board[pos] != ' ');
    board[pos] = hflag;
}


void computerMove(char board[], char cpflag) {
    int choice;
    do {
        choice = rand() % 9; 
    } while (board[choice] != ' '); 
    printf("Computer played %d\n", choice);
    board[choice] = cpflag;
}


char checkWinner(char board[]) {
    
    int wins[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
        {0, 4, 8}, {2, 4, 6}             // Diagonals
    };

    for (int i = 0; i < 8; i++) {
        if (board[wins[i][0]] != ' ' && 
            board[wins[i][0]] == board[wins[i][1]] && 
            board[wins[i][1]] == board[wins[i][2]]) {
            return board[wins[i][0]]; 
        }
    }


    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') return ' ';
    }

    return 'D'; // draw
}



int main(){

    char board[9];
    char winner = ' ';
    char hflag ,cpflag;

    srand(time(NULL));

    for(int i=0;i<9;i++){
        board[i]=' ';
    }
    

    printf("\nChoose your flag X or O\n");
    do {
        scanf(" %c", &hflag);
    }while (hflag != 'X' && hflag !='O');

    cpflag = (hflag == 'X') ? 'O' : 'X';
    
    int turn = Roundstarter();

    while (winner == ' ') {
        printf("\n"); 
        displayBoard(board);

        if (turn == -1) {
            humanMove(board, hflag);
            turn = 1; // cp
        } else {
            printf("\nComputer is thinking...\n");
            computerMove(board, cpflag);
            turn = -1; // h
        }

        winner = checkWinner(board);
    }

    displayBoard(board); 

    if (winner == 'D') {
        printf("It's a draw!\n");
    }else{
        printf("The winner is %c!\n", winner);
    } 

    return 0;
}