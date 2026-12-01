
#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int alphaBeta(int depth, int index, int maximizing,
              int values[], int alpha, int beta) {

    if(depth == 3)
        return values[index];

    if(maximizing) {
        int best = -1000;

        for(int i = 0; i < 2; i++) {
            int val = alphaBeta(depth + 1,
                                index * 2 + i,
                                0, values, alpha, beta);

            best = max(best, val);
            alpha = max(alpha, best);

            if(beta <= alpha) {
                printf("Branch pruned!\n");
                break;
            }
        }

        return best;
    }
    else {
        int best = 1000;

        for(int i = 0; i < 2; i++) {
            int val = alphaBeta(depth + 1,
                                index * 2 + i,
                                1, values, alpha, beta);

            best = min(best, val);
            beta = min(beta, best);

            if(beta <= alpha) {
                printf("Branch pruned!\n");
                break;
            }
        }

        return best;
    }
}

int main() {
    int values[8];

    printf("Enter 8 leaf node values:\n");

    for(int i = 0; i < 8; i++)
        scanf("%d", &values[i]);

    int result = alphaBeta(0, 0, 1,
                           values, -1000, 1000);

    printf("\nOptimal value: %d\n", result);

    return 0;
}
