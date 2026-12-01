
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int board[MAX];
int n;

int heuristic() {
    int conflicts = 0;

    for(int i = 0; i < n; i++) {
        for(int j = i + 1; j < n; j++) {
            if(board[i] == board[j] ||
               abs(board[i] - board[j]) == abs(i - j)) {
                conflicts++;
            }
        }
    }

    return conflicts;
}

void display() {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(board[j] == i)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

int hillClimbing() {
    while(1) {
        int current = heuristic();

        if(current == 0)
            return 1;

        int best = current;
        int bestCol = -1;
        int bestRow = -1;

        for(int col = 0; col < n; col++) {
            int oldRow = board[col];

            for(int row = 0; row < n; row++) {
                if(row == oldRow)
                    continue;

                board[col] = row;
                int h = heuristic();

                if(h < best) {
                    best = h;
                    bestCol = col;
                    bestRow = row;
                }
            }

            board[col] = oldRow;
        }

        if(bestCol == -1)
            return 0;

        board[bestCol] = bestRow;
    }
}

int main() {
    printf("Enter number of queens: ");
    scanf("%d", &n);

    if(n < 1 || n > MAX) {
        printf("Invalid N!\n");
        return 0;
    }

    for(int i = 0; i < n; i++)
        board[i] = rand() % n;

    printf("\nInitial Board:\n");
    display();

    if(hillClimbing()) {
        printf("\nSolution Found!\n");
        display();
        printf("Heuristic Value: %d\n", heuristic());
    }
    else {
        printf("\nLocal Minimum Reached!\n");
        printf("No solution found.\n");
        printf("Final Heuristic: %d\n", heuristic());
    }

    return 0;
}
