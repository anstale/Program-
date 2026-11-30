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

void movePlayer(char dir) {
    int nextR = playerR;
    int nextC = playerC;

    if (dir == 'w' || dir == 'W') nextR--;
    else if (dir == 's' || dir == 'S') nextR++;
    else if (dir == 'a' || dir == 'A') nextC--;
    else if (dir == 'd' || dir == 'D') nextC++;
    else return;

    char target = map[nextR][nextC];

    if (target == '#') {
        printf(">> 벽에 막혀 이동할 수 없습니다!\n");
        return;
    }

    // 기존 위치 비우고 새 위치로 이동
    map[playerR][playerC] = '.';
    playerR = nextR;
    playerC = nextC;
    map[playerR][playerC] = '@';
}

int main() {
    char input;

    while (gameOver == 0) {
        printMap();
        scanf(" %c", &input); // 앞 공백으로 엔터(\n) 버퍼 무시

        if (input == 'q' || input == 'Q') {
            printf("게임을 종료합니다.\n");
            break;
        }

        movePlayer(input);
    }

    return 0;
}