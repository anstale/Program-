#include <stdio.h>

#define ROWS 8
#define COLS 10

// 맵 구성: # 벽, . 길, @ 플레이어, M 몬스터, * 보물, > 출구
char map[ROWS][COLS + 1] = {
    "##########",
    "#@..*....#",
    "#.##.###.#",
    "#....#...#",
    "#.##...M.#",
    "#..*###..#",
    "#.......>#",
    "##########"
};

int playerR = 1, playerC = 1;
int monsterR = 4, monsterC = 7;
int hp = 3;
int score = 0;
int gameOver = 0; // 0: 진행중, 1: 클리어, -1: 패배

void printMap() {
    printf("\n=== MINI ROGUE (HP: %d | TREASURE: %d) ===\n", hp, score);
    for (int i = 0; i < ROWS; i++) {
        printf("%s\n", map[i]);
    }
    printf("이동 입력 (w:상, a:좌, s:하, d:우, q:종료): ");
}

int main() {
    printMap();
    return 0;
}