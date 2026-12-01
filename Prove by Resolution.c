
#include <stdio.h>
#include <string.h>

int main() {
    int step = 1;

    printf("KNOWLEDGE BASE:\n\n");

    printf("1. Human(John)\n");
    printf("2. NOT Human(x) OR Mortal(x)\n");
    printf("3. NOT Mortal(x) OR Dies(x)\n");

    printf("\nQUERY: Dies(John)\n");

    printf("\nNEGATED QUERY:\n");
    printf("NOT Dies(John)\n");

    printf("\nRESOLUTION STEPS:\n");

    printf("\nStep %d: Human(John)\n", step++);

    printf("Step %d: NOT Human(x) OR Mortal(x)\n", step++);

    printf("Unify x = John\n");

    printf("Step %d: Mortal(John)\n", step++);

    printf("Step %d: NOT Mortal(x) OR Dies(x)\n", step++);

    printf("Unify x = John\n");

    printf("Step %d: Dies(John)\n", step++);

    printf("Step %d: NOT Dies(John)\n", step++);

    printf("\nResolving complementary literals...\n");

    printf("Dies(John) AND NOT Dies(John)\n");

    printf("\nStep %d: EMPTY CLAUSE (NULL)\n", step++);

    printf("\nQUERY PROVED!\n");
    printf("Knowledge Base entails Dies(John).\n");

    return 0;
}
