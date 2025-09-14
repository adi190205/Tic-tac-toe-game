#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define PLAYER 'X'
#define COMPUTER 'O'

void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void printBoard(char board[3][3]) {
    printf("\n");
    printf(" %c | %c | %c\n", board[0][0], board[0][1], board[0][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n", board[1][0], board[1][1], board[1][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n\n", board[2][0], board[2][1], board[2][2]);
}

int isMovesLeft(char board[3][3]) {
    for (int i = 0; i < 3; i++)
       for (int j = 0; j < 3; j++)
           if (board[i][j] == ' ')
               return 1;
    return 0;
}

int evaluate(char b[3][3]) {
    for (int row = 0; row < 3; row++) {
        if (b[row][0] == b[row][1] && b[row][1] == b[row][2]) {
            if (b[row][0] == COMPUTER) return 10;
            else if (b[row][0] == PLAYER) return -10;
        }
    }
    for (int col = 0; col < 3; col++) {
        if (b[0][col] == b[1][col] && b[1][col] == b[2][col]) {
            if (b[0][col] == COMPUTER) return 10;
            else if (b[0][col] == PLAYER) return -10;
        }
    }
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2]) {
        if (b[0][0] == COMPUTER) return 10;
        else if (b[0][0] == PLAYER) return -10;
    }
    if (b[0][2] == b[1][1] && b[1][1] == b[2][0]) {
        if (b[0][2] == COMPUTER) return 10;
        else if (b[0][2] == PLAYER) return -10;
    }
    return 0;
}

int minimax(char board[3][3], int depth, int isMax) {
    int score = evaluate(board);
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (!isMovesLeft(board)) return 0;

    if (isMax) {
        int best = INT_MIN;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = COMPUTER;
                    int val = minimax(board, depth + 1, 0);
                    board[i][j] = ' ';
                    if (val > best) best = val;
                }
            }
        }
        return best;
    } else {
        int best = INT_MAX;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = PLAYER;
                    int val = minimax(board, depth + 1, 1);
                    board[i][j] = ' ';
                    if (val < best) best = val;
                }
            }
        }
        return best;
    }
}

void findBestMove(char board[3][3], int *bestRow, int *bestCol) {
    int bestVal = INT_MIN;
    *bestRow = -1;
    *bestCol = -1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = COMPUTER;
                int moveVal = minimax(board, 0, 0);
                board[i][j] = ' ';
                if (moveVal > bestVal) {
                    *bestRow = i;
                    *bestCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
}

int checkResult(char board[3][3]) {
    int score = evaluate(board);
    if (score == 10) {
        printBoard(board);
        printf("Computer (O) wins!\n");
        return 1;
    } else if (score == -10) {
        printBoard(board);
        printf("Player (X) wins!\n");
        return 1;
    } else if (!isMovesLeft(board)) {
        printBoard(board);
        printf("It's a draw.\n");
        return 1;
    }
    return 0;
}

void twoPlayerMode() {
    char board[3][3];
    for (int i = 0; i < 3; i++)
       for (int j = 0; j < 3; j++)
           board[i][j] = ' ';
    int row, col;
    char turn = PLAYER;
    while (1) {
        printBoard(board);
        printf("Player %c, enter your move (row col): ", turn);
        if (scanf("%d %d", &row, &col) != 2) {
            clear_stdin();
            continue;
        }
        if (row < 1 || row > 3 || col < 1 || col > 3) continue;
        row--; col--;
        if (board[row][col] != ' ') continue;
        board[row][col] = turn;
        if (checkResult(board)) break;
        turn = (turn == PLAYER) ? COMPUTER : PLAYER;
    }
}

void humanVsComputerMode() {
    char board[3][3];
    for (int i = 0; i < 3; i++)
       for (int j = 0; j < 3; j++)
           board[i][j] = ' ';
    int choice;
    printf("Do you want to play first (1) or second (2)? ");
    if (scanf("%d", &choice) != 1) {
        clear_stdin();
        choice = 1;
    }
    int humanFirst = (choice == 1);

    while (1) {
        if (humanFirst) {
            printBoard(board);
            int r, c;
            printf("Your move (row col): ");
            if (scanf("%d %d", &r, &c) != 2) {
                clear_stdin();
                continue;
            }
            if (r < 1 || r > 3 || c < 1 || c > 3) continue;
            r--; c--;
            if (board[r][c] != ' ') continue;
            board[r][c] = PLAYER;
            if (checkResult(board)) break;
            int br, bc;
            findBestMove(board, &br, &bc);
            if (br == -1) break;
            board[br][bc] = COMPUTER;
            printf("Computer placed O at %d %d\n", br+1, bc+1);
            if (checkResult(board)) break;
        } else {
            int br, bc;
            findBestMove(board, &br, &bc);
            if (br != -1) {
                board[br][bc] = COMPUTER;
                printf("Computer placed O at %d %d\n", br+1, bc+1);
            }
            if (checkResult(board)) break;
            printBoard(board);
            int r, c;
            printf("Your move (row col): ");
            if (scanf("%d %d", &r, &c) != 2) {
                clear_stdin();
                continue;
            }
            if (r < 1 || r > 3 || c < 1 || c > 3) continue;
            r--; c--;
            if (board[r][c] != ' ') continue;
            board[r][c] = PLAYER;
            if (checkResult(board)) break;
        }
    }
}

int main() {
    printf("Tic-Tac-Toe\n");
    printf("1) Two players\n");
    printf("2) Play vs Computer\n");
    printf("Choose mode: ");
    int mode;
    if (scanf("%d", &mode) != 1) {
        clear_stdin();
        return 0;
    }
    if (mode == 1) twoPlayerMode();
    else if (mode == 2) humanVsComputerMode();
    return 0;
}
