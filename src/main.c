#include <stdio.h>
#include "board.h"
#include "game.h"
#include <wchar.h>
#include <locale.h>

//board.c 와 game.c 에서 extern 선언으로 사용
int board[15][15];

int main(void){
  // 실행 환경(터미널)의 문자 설정을 따르도록 한다.
  setlocale(LC_ALL, "");
  initBoard();
  newTurn();
  return 0;
}
