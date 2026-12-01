
#include <stdio.h>
#include <string.h>

#define MAX 20

char human[MAX][20];
char mortal[MAX][20];
char canDie[MAX][20];

int hCount = 0, mCount = 0, dCount = 0;

int exists(char arr[][20], int count, char name[]) {
    for(int i = 0; i < count; i++) {
        if(strcmp(arr[i], name) == 0)
            return 1;
    }
    return 0;
}

void forwardChaining() {
    int changed;

    do {
        changed = 0;

        // Rule 1: Human(x) -> Mortal(x)
        for(int i = 0; i < hCount; i++) {
            if(!exists(mortal, mCount, human[i])) {
                strcpy(mortal[mCount++], human[i]);

                printf("Derived: Mortal(%s)\n", human[i]);
                changed = 1;
            }
        }

        // Rule 2: Mortal(x) -> CanDie(x)
        for(int i = 0; i < mCount; i++) {
            if(!exists(canDie, dCount, mortal[i])) {
                strcpy(canDie[dCount++], mortal[i]);

                printf("Derived: CanDie(%s)\n", mortal[i]);
                changed = 1;
            }
        }

    } while(changed);
}

int main() {
    int n;
    char name[20];
    char query[20];

    printf("Enter number of human facts: ");
    scanf("%d", &n);

    printf("Enter human names:\n");

    for(int i = 0; i < n; i++) {
        scanf("%19s", name);

        if(!exists(human, hCount, name))
            strcpy(human[hCount++], name);
    }

    printf("\nEnter query name: ");
    scanf("%19s", query);

    printf("\nKnowledge Base:\n");

    printf("Human(x) -> Mortal(x)\n");
    printf("Mortal(x) -> CanDie(x)\n");

    printf("\nForward Reasoning:\n");

    forwardChaining();

    printf("\nQuery: CanDie(%s)\n", query);

    if(exists(canDie, dCount, query))
        printf("Query Proved: TRUE\n");
    else
        printf("Query Not Proved: FALSE\n");

    return 0;
}
