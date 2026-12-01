
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 8

int board[N];

int heuristic() {
    int conflicts = 0;

    for(int i = 0; i < N; i++) {
        for(int j = i + 1; j < N; j++) {
            if(board[i] == board[j] ||
               abs(board[i] - board[j]) == abs(i - j)) {
                conflicts++;
            }
        }
    }

    return conflicts;
}

void display() {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if(board[j] == i)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

int simulatedAnnealing() {
    double temperature = 100.0;
    double coolingRate = 0.995;

    while(temperature > 0.0001) {

        int current = heuristic();

        if(current == 0)
            return 1;

        int col = rand() % N;
        int oldRow = board[col];

        int newRow = rand() % N;

        while(newRow == oldRow)
            newRow = rand() % N;

        board[col] = newRow;

        int next = heuristic();
        int delta = next - current;

        if(delta > 0) {
            double probability = exp(-delta / temperature);
            double randomValue = (double)rand() / RAND_MAX;

            if(randomValue > probability)
                board[col] = oldRow;
        }

        temperature *= coolingRate;
    }

    return heuristic() == 0;
}

int main() {
    srand(time(NULL));

    for(int i = 0; i < N; i++)
        board[i] = rand() % N;

    printf("Initial Board:\n");
    display();

    if(simulatedAnnealing()) {
        printf("\nSolution Found!\n");
        display();
        printf("Heuristic Value: %d\n", heuristic());
    }
    else {
        printf("\nSolution Not Found!\n");
        printf("Heuristic Value: %d\n", heuristic());
    }

    return 0;
}
