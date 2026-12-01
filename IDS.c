
#include <stdio.h>
#include <stdlib.h>

int goal[9] = {1,2,3,4,5,6,7,8,0};

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int nodes = 0;

int isGoal(int a[]) {
    for(int i = 0; i < 9; i++)
        if(a[i] != goal[i])
            return 0;
    return 1;
}

void display(int a[]) {
    for(int i = 0; i < 9; i++) {
        printf("%d ", a[i]);
        if(i % 3 == 2)
            printf("\n");
    }
    printf("\n");
}

int dfs(int a[], int depth, int path[]) {
    nodes++;

    if(isGoal(a)) {
        printf("\nGoal State Found!\n");
        display(a);
        return 1;
    }

    if(depth == 0)
        return 0;

    int pos = 0;

    for(int i = 0; i < 9; i++)
        if(a[i] == 0)
            pos = i;

    int x = pos / 3;
    int y = pos % 3;

    for(int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if(nx >= 0 && nx < 3 && ny >= 0 && ny < 3) {
            int b[9];

            for(int j = 0; j < 9; j++)
                b[j] = a[j];

            int newPos = nx * 3 + ny;

            b[pos] = b[newPos];
            b[newPos] = 0;

            int repeated = 0;

            for(int j = 0; j < 9; j++) {
                if(path[j] == 0) {
                    break;
                }
            }

            if(dfs(b, depth - 1, path))
                return 1;
        }
    }

    return 0;
}

int main() {
    int a[9], path[9] = {0};

    printf("Enter initial puzzle:\n");

    for(int i = 0; i < 9; i++)
        scanf("%d", &a[i]);

    for(int depth = 0; depth <= 30; depth++) {
        printf("\nSearching at depth %d...\n", depth);

        if(dfs(a, depth, path)) {
            printf("Solution Found at depth %d\n", depth);
            printf("Nodes visited: %d\n", nodes);
            return 0;
        }
    }

    printf("Solution not found!\n");

    return 0;
}
