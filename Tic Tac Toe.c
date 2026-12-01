
#include <stdio.h>

char board[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

void display() {
    printf("\n");
    for(int i = 0; i < 3; i++) {
        printf(" %c | %c | %c\n", board[i][0], board[i][1], board[i][2]);
        if(i < 2)
            printf("---|---|---\n");
    }
}

int checkWin() {
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
            return 1;

        if(board[0][i] == board[1][i] &&
           board[1][i] == board[2][i])
            return 1;
    }

    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
        return 1;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
        return 1;

    return 0;
}

int main() {
    int choice, player = 1, moves = 0;
    char mark;

    while(moves < 9) {
        display();

        mark = (player == 1) ? 'X' : 'O';

        printf("Player %d (%c), enter position: ", player, mark);
        scanf("%d", &choice);

        if(choice < 1 || choice > 9 ||
           board[(choice-1)/3][(choice-1)%3] == 'X' ||
           board[(choice-1)/3][(choice-1)%3] == 'O') {
            printf("Invalid move! Try again.\n");
            continue;
        }

        board[(choice-1)/3][(choice-1)%3] = mark;
        moves++;

        if(checkWin()) {
            display();
            printf("Player %d wins!\n", player);
            return 0;
        }

        player = (player == 1) ? 2 : 1;
    }

    display();
    printf("Game Draw!\n");

    return 0;
}
