#ifndef GAME_H
#define GAME_H


#define EMPTY 0
#define BLACK 1
#define WHITE 2

// 오목(가로·세로·대각선 5개 연속)이 만들어졌는지 검사한다.
// 반환: 이긴 쪽의 색(BLACK 또는 WHITE), 아직 승자가 없으면 0
int isGameEnd();
// (row, col) 칸이 비어 있어 돌을 놓을 수 있는지 검사한다. (인덱스는 0~14)
// 반환: 놓을 수 있으면 1, 아니면 0
int isValidPlace(int row, int col);
// 게임이 끝났을 때 결과를 출력하고, 다시 할지 y/n 으로 묻는다.
void restartGame();
// 플레이어에게 행/열을 입력받아 올바른 값이면 돌을 놓는다.
void inputMove();
// (row, col) 칸에 color 색 돌을 놓고 차례를 넘긴다. (인덱스는 0~14)
void placeStone(int row, int col, int color);

void clearScreen();
void newTurn();
#endif
