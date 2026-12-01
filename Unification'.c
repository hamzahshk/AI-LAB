
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 20

char sub[MAX][MAX];
char value[MAX][MAX];
int count = 0;

int isVariable(char s[]) {
    return islower(s[0]);
}

int find(char s[]) {
    for(int i = 0; i < count; i++) {
        if(strcmp(sub[i], s) == 0)
            return i;
    }
    return -1;
}

int unify(char a[], char b[]) {

    if(strcmp(a, b) == 0)
        return 1;

    if(isVariable(a)) {
        int i = find(a);

        if(i != -1)
            return unify(value[i], b);

        strcpy(sub[count], a);
        strcpy(value[count], b);
        count++;
        return 1;
    }

    if(isVariable(b))
        return unify(b, a);

    return 0;
}

int main() {
    char p1[20], p2[20];
    char a[MAX][MAX], b[MAX][MAX];
    int n, m;

    printf("Enter first predicate: ");
    scanf("%s", p1);

    printf("Enter second predicate: ");
    scanf("%s", p2);

    if(strcmp(p1, p2) != 0) {
        printf("Unification Failed!\n");
        return 0;
    }

    printf("Enter number of arguments: ");
    scanf("%d", &n);

    printf("Enter arguments of first predicate:\n");
    for(int i = 0; i < n; i++)
        scanf("%s", a[i]);

    printf("Enter arguments of second predicate:\n");
    for(int i = 0; i < n; i++)
        scanf("%s", b[i]);

    int success = 1;

    for(int i = 0; i < n; i++) {
        if(!unify(a[i], b[i])) {
            success = 0;
            break;
        }
    }

    if(success) {
        printf("\nUnification Successful!\n");

        if(count == 0)
            printf("No substitution required.\n");

        for(int i = 0; i < count; i++)
            printf("%s = %s\n", sub[i], value[i]);
    }
    else {
        printf("\nUnification Failed!\n");
    }

    return 0;
}
