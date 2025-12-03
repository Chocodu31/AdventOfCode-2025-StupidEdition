#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <string.h>

int main(int argc, char const *argv[])
{
	// FILE SETUP //
    FILE *f = fopen("input.txt", "r");
    char ligne[512];
    int ANSWER = 0;
	// FILE SETUP //

    while (fgets(ligne, sizeof(ligne), f)) {
        int max = 0;
        for (int i = 0; i < strlen(ligne); i++) {
            int val_gauche = ligne[i] - '0';
            for (int j = i + 1; j < strlen(ligne); j++) {
                int val_droite = ligne[j] - '0';
                int val = val_gauche * 10 + val_droite;
                if (val > max) max = val;
            }
        }
        ANSWER += max;
    }

    // NOTE A MOI MÊME RECURSION GO BRUH P2

    printf("Answer : %d\n", ANSWER);

    fclose(f);
    return 0;
}

