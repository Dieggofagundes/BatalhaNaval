 
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define ROWS 10
#define COLS 10

#define WATER '~'
#define SHIP  'N'
#define HIT   'X'
#define MISS  'O'
void initialize_board(char board[ROWS][COLS]);
void print_board(char board[ROWS][COLS]);
int  place_ships(char board[ROWS][COLS]);
void clear_screen(void);


char enemy_board[ROWS][COLS]; 
char player_view[ROWS][COLS]; 

int main() {
    int total_ship_parts = 0;
    int total_hits = 0;

    /* seed RNG for randomized ship placement */
    srand((unsigned)time(NULL));

    initialize_board(enemy_board);
    initialize_board(player_view);

    total_ship_parts = place_ships(enemy_board);

    clear_screen();
    printf("--- BEM-VINDO A BATALHA NAVAL ---\n\n");
    printf("Existem navios inimigos escondidos neste tabuleiro de %dx%d.\n", ROWS, COLS);
    printf("Seu objetivo é afundar todas as %d partes dos navios.\n", total_ship_parts);
    printf("Use coordenadas como A0, B5, J9, etc.\n\n");
    printf("Pressione Enter para começar...");
    {
        char pausebuf[8]; fgets(pausebuf, sizeof(pausebuf), stdin);
    }
    
        while (total_hits < total_ship_parts) {
        clear_screen();
        printf("--- Tabuleiro de Tiros (%d acertos de %d) ---\n", total_hits, total_ship_parts);
        print_board(player_view); 

        char row_char;
        int col_num;
        int row_num = -1;

        printf("\nDigite sua coordenada para atirar (ex: B5): ");
        
        /* read a whole line and parse it to avoid leftover-newline problems */
        char input[32];
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Erro de leitura. Tente novamente.\n");
            continue;
        }

        if (sscanf(input, " %c%d", &row_char, &col_num) != 2) {
            printf("Formato inválido! Use LetraNumero (ex: A0, C7).\n");
            printf("Pressione Enter para tentar novamente...");
            /* wait for Enter (safe because we're using fgets) */
            fgets(input, sizeof(input), stdin);
            continue;
        }

        row_num = toupper(row_char) - 'A';

        if (row_num < 0 || row_num >= ROWS || col_num < 0 || col_num >= COLS) {
            printf("Coordenada fora do tabuleiro! Use A-J e 0-9.\n");
            printf("Pressione Enter para tentar novamente...");
            char pausebuf[8]; fgets(pausebuf, sizeof(pausebuf), stdin);
            continue;
        }
        if (player_view[row_num][col_num] != WATER) {
            printf("Você já atirou em %c%d! Tente outro lugar.\n", toupper(row_char), col_num);
            printf("Pressione Enter para tentar novamente...");
            char pausebuf[8]; fgets(pausebuf, sizeof(pausebuf), stdin);
            continue;
        }

        if (enemy_board[row_num][col_num] == SHIP) {
            printf("\n>>> FOGO! Você acertou um navio em %c%d!\n", toupper(row_char), col_num);
            player_view[row_num][col_num] = HIT;
            total_hits++;
        } else {
            printf("\n>>> ÁGUA! Você errou em %c%d.\n", toupper(row_char), col_num);
            player_view[row_num][col_num] = MISS;
        }
        
        printf("Pressione Enter para continuar...");
        char pausebuf[8]; fgets(pausebuf, sizeof(pausebuf), stdin);
    }

    clear_screen();
    printf("=========================================\n");
    printf("         VITORIA! PARABENS!\n");
    printf("=========================================\n\n");
    printf("Você afundou todos os %d pedaços de navios inimigos!\n\n", total_ship_parts);
    printf("Este foi o seu tabuleiro final:\n");
    print_board(player_view); 
    printf("\nObrigado por jogar!\n");

    return 0; 
}


void initialize_board(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = WATER;
        }
    }
}

void print_board(char board[ROWS][COLS]) {
    printf("   "); 
    for (int j = 0; j < COLS; j++) {
        printf("%d ", j);
    }
    printf("\n");
    /* dynamic horizontal border depending on number of columns */
    int border_len = COLS * 2 + 6; /* estimate width for dash line */
    printf("  "); for (int b = 0; b < border_len; b++) putchar('-');
    printf("\n");

    for (int i = 0; i < ROWS; i++) {
        printf("%c | ", 'A' + i);

        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }

    printf("  "); for (int b = 0; b < border_len; b++) putchar('-');
    printf("\n");
}

int place_ships(char board[ROWS][COLS]) {
    /* standard battleship sizes */
    int ship_lengths[] = {5, 4, 3, 3, 2};
    int nships = sizeof(ship_lengths) / sizeof(ship_lengths[0]);
    int total_parts = 0;

    for (int s = 0; s < nships; s++) {
        int len = ship_lengths[s];
        int placed = 0;

        /* try random placements first */
        for (int attempt = 0; attempt < 1000 && !placed; attempt++) {
            int dir = rand() % 2; /* 0 = horizontal, 1 = vertical */
            int r = rand() % ROWS;
            int c = rand() % COLS;

            if (dir == 0) {
                if (c + len > COLS) continue;
                int ok = 1;
                for (int k = 0; k < len; k++) if (board[r][c + k] == SHIP) { ok = 0; break; }
                if (!ok) continue;
                for (int k = 0; k < len; k++) board[r][c + k] = SHIP;
                placed = 1;
            } else {
                if (r + len > ROWS) continue;
                int ok = 1;
                for (int k = 0; k < len; k++) if (board[r + k][c] == SHIP) { ok = 0; break; }
                if (!ok) continue;
                for (int k = 0; k < len; k++) board[r + k][c] = SHIP;
                placed = 1;
            }
        }

        /* fallback: deterministic scan to guarantee placement */
        if (!placed) {
            for (int i = 0; i < ROWS && !placed; i++) {
                for (int j = 0; j < COLS && !placed; j++) {
                    if (j + len <= COLS) {
                        int ok = 1;
                        for (int k = 0; k < len; k++) if (board[i][j + k] == SHIP) { ok = 0; break; }
                        if (ok) { for (int k = 0; k < len; k++) board[i][j + k] = SHIP; placed = 1; break; }
                    }
                    if (i + len <= ROWS) {
                        int ok = 1;
                        for (int k = 0; k < len; k++) if (board[i + k][j] == SHIP) { ok = 0; break; }
                        if (ok) { for (int k = 0; k < len; k++) board[i + k][j] = SHIP; placed = 1; break; }
                    }
                }
            }
        }

        /* increase total even if fallback used */
        total_parts += len;
    }

    return total_parts;
}

void clear_screen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}


/* clear_input_buffer removed; using fgets for all input/pause handling */