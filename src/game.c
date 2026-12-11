#include "game.h"
#include "board.h"
#include <stdio.h>
#include <stdlib.h>   


extern int board[15][15];

int turn = BLACK;

//무승부 판정을 위해 사용
static int moveCount = 0;

// 화면 지우기 -> 보드 출력 -> 끝났으면 결과/재시작 -> 입력 받기
void newTurn() {
    clearScreen();
    printBoard();           

    if(isGameEnd() != 0 || moveCount == 15 * 15) {
        restartGame();
    }
    printf("%s's turn.\n", turn == BLACK ? "Black" : "White");   
    inputMove();
}

// 5개가 연속으로 놓인 곳이 있는지 검사한다.
int isGameEnd() {
    for(int i = 0; i < 15; i++) {
        for(int j = 0; j < 15; j++) {
            if(board[i][j] != EMPTY) {    
                int color = board[i][j];
                // → 
                if(j <= 10 && board[i][j+1] == color && board[i][j+2] == color && board[i][j+3] == color && board[i][j+4] == color) {
                    return color;
                }
                // ↓ 
                if(i <= 10 && board[i+1][j] == color && board[i+2][j] == color && board[i+3][j] == color && board[i+4][j] == color) {
                    return color;
                }
                // ↘ 
                if(i <= 10 && j <= 10 && board[i+1][j+1] == color && board[i+2][j+2] == color && board[i+3][j+3] == color && board[i+4][j+4] == color) {
                    return color;
                }
                // ↗
                if(i >= 4 && j <= 10 && board[i-1][j+1] == color && board[i-2][j+2] == color && board[i-3][j+3] == color && board[i-4][j+4] == color) {
                    return color;
                }
            }
        }
    }
    return 0; 
}

int isValidPlace(int row, int col) {
    if(board[row][col] == EMPTY) {
        return 1; // 놓을 수 있음
    }
    return 0;     // 이미 돌이 있음
}


static void printResult(void) {
    int winner = isGameEnd();
    if(winner == BLACK) {
        printf("Black wins!\n");
    } else if(winner == WHITE) {
        printf("White wins!\n");
    } else {
        printf("Draw!\n");
    }
}


void restartGame() {
    char choice = '\0';
    printResult();

    while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N') {
        printf("Do you want to restart? (y/n): ");

        //1이 아니면 EOF이므로 종료
        if (scanf(" %c", &choice) != 1) {
            printf("\nGame over.\n");
            exit(0);
        }
        if (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N') {
            clearScreen();
            printBoard();
            printResult();
            printf("Invalid input. Please enter 'y' or 'n'.\n");
        }
    }

    if(choice == 'y' || choice == 'Y') {
        initBoard();
        turn = BLACK;
        moveCount = 0;
        newTurn();
    }
    else{
        printf("Game over.\n");
        exit(0);
    }
}


// 범위(1~15) 안이고 빈 칸일 때까지 반복해서 묻고, 올바른 값이 들어오면 돌을 놓는다.
void inputMove() {
    int row = 0;
    int col = 0;
    int validInput = 0; 

    while (!validInput) {
        printf("Enter row and column: ");

        // scanf 는 읽는 데 성공한 항목의 개수를 반환한다. (정상이면 2)
        int n = scanf("%d %d", &row, &col);
        if (n == EOF) {
            printf("\nGame over.\n");
            exit(0);
        }
        if (n != 2) {                   
            // 숫자가 아닌 값(예: 문자)을 입력한 경우
            // 읽지 못한 문자는 입력 버퍼에 그대로 남아 있다.
            // 한 줄을 통째로 비워 주지 않으면 같은 문자를 계속 읽으려다 무한 반복된다.
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Please enter two numbers.\n");
            continue;
        }

        if (row < 1 || row > 15 || col < 1 || col > 15) {
            printf("Please enter a row and column between 1 and 15.\n");
        } else if (!isValidPlace(row - 1, col - 1)) {
            printf("Invalid position.\n");
        } else {
            validInput = 1;
        }
    }

    // 사용자는 1~15로 입력하지만 배열 인덱스는 0~14이므로 1을 빼 주기
    if (validInput) {
        placeStone(row-1, col-1, turn);
    }
}

void placeStone(int row, int col, int color) {
    if(isValidPlace(row, col)) {
        board[row][col] = color;
        moveCount++;
        turn = (turn == BLACK) ? WHITE : BLACK;
        newTurn();
    }
    else{
        printf("Invalid position.\n");
    }
}

void clearScreen(void) {
    printf("\033[2J\033[H");
    fflush(stdout);     
}
