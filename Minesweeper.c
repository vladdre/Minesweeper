#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    // Se initializeaza tabla de joc 3x3 cu 2 bombe
    int board[3][3] = {0};
    int revealed[3][3] = {0};
    int bombs = 2, safe_cells = 9 - bombs;
    int x, y, i, j, revealed_count = 0;

    // Plasarea bombelor aleatoriu
    srand(time(NULL));
    while (bombs > 0) {
        int bx = rand() % 3;
        int by = rand() % 3;
        if (board[bx][by] == 0) {
            board[bx][by] = -1;
            bombs--;
        }
    }

    printf("Minesweeper 3x3\n");

    while (1) {

        // Afisarea tablei
        printf("\nTabla:\n    1 2 3\n");
        printf("  --------\n");
        for (i = 0; i < 3; i++) {
            printf("%d | ", i + 1);
            for (j = 0; j < 3; j++) {
                if (revealed[i][j])
                    if (board[i][j] == -1) printf("* ");
                    else printf("%d ", board[i][j]);
                else
                    printf("? ");
            }
            printf("\n");
        }

        // Citirea pozitiei de la jucator
        printf("Alege pozitia (linie coloana): ");
        scanf("%d %d", &x, &y);
        x--; 
        y--; 

        // Verificarea pozitiei
        if (x < 0 || x > 2 || y < 0 || y > 2) {
            printf("Pozitie invalida!\n");
            continue;
        }
        if (revealed[x][y]) {
            printf("Deja ai ales acea pozitie!\n");
            continue;
        }

        revealed[x][y] = 1;

        if (board[x][y] == -1) {
            printf("\nBoom! Ai nimerit o bomba!\n");
            break;
        }

        // Numara bombele din jur
        int count = 0;
        for (i = -1; i <= 1; i++)
            for (j = -1; j <= 1; j++)
                if (x + i >= 0 && x + i < 3 && y + j >= 0 && y + j < 3)
                    if (board[x + i][y + j] == -1)
                        count++;

        board[x][y] = count;
        revealed_count++;

        // Verificarea castigului
        if (revealed_count == safe_cells) {
            printf("\nFelicitari! Ai descoperit toate celulele sigure!\n");
            break;
        }
    }

    // Dezvaluirea intregii table la final
    for (x = 0; x < 3; x++)
        for (y = 0; y < 3; y++)
            if (board[x][y] != -1) {
                int count = 0;
                for (i = -1; i <= 1; i++)
                    for (j = -1; j <= 1; j++)
                        if (x + i >= 0 && x + i < 3 && y + j >= 0 && y + j < 3)
                            if (board[x + i][y + j] == -1)
                                count++;
                board[x][y] = count;
            }

    // Afisarea tablei finale
    printf("\nTabla finala:\n    1 2 3\n");
    printf("  --------\n");
    for (i = 0; i < 3; i++) {
        printf("%d | ", i + 1);
        for (j = 0; j < 3; j++) {
            if (board[i][j] == -1) printf("* ");
            else printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}