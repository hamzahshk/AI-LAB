
#include <stdio.h>

int main() {
    int P, Q, R;
    int kb, query;
    int entails = 1;
    int models = 0;

    printf("Knowledge Base:\n");
    printf("1. P -> Q\n");
    printf("2. Q -> R\n");
    printf("3. P\n");

    printf("\nQuery: R\n");

    for(P = 0; P <= 1; P++) {
        for(Q = 0; Q <= 1; Q++) {
            for(R = 0; R <= 1; R++) {

                // Check knowledge base
                kb = ((!P || Q) &&
                      (!Q || R) &&
                      P);

                // Check query
                query = R;

                if(kb) {
                    models++;

                    printf("\nP=%d Q=%d R=%d", P, Q, R);
                    printf(" | KB=True");

                    if(query)
                        printf(" | Query=True");
                    else {
                        printf(" | Query=False");
                        entails = 0;
                    }
                }
            }
        }
    }

    printf("\n\nTotal satisfying models: %d\n", models);

    if(entails)
        printf("KB entails Query (TRUE)\n");
    else
        printf("KB does not entail Query (FALSE)\n");

    return 0;
}
