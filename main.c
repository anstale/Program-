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
    if (target == '*') {
        score += 10;
        printf(">> 보물을 획득했습니다! (+10점)\n");
    } else if (target == 'M') {
        hp--;
        printf(">> 몬스터와 부딪혔습니다! (HP -1)\n");
        if (hp <= 0) {
            gameOver = -1;
            return;
        }
    } else if (target == '>') {
        gameOver = 1;
        return;
    }

    // 기존 위치 비우고 새 위치로 이동
    map[playerR][playerC] = '.';
    playerR = nextR;
    playerC = nextC;
    map[playerR][playerC] = '@';
}

void moveMonster() {
    if (gameOver != 0) return;

    int nextR = monsterR;
    int nextC = monsterC;

    // 플레이어와 행/열 차이를 비교해 한 칸씩 접근
    if (monsterR < playerR) nextR++;
    else if (monsterR > playerR) nextR--;
    else if (monsterC < playerC) nextC++;
    else if (monsterC > playerC) nextC--;

    // 이동할 칸이 빈 길(.)이거나 플레이어(@)일 때만 이동
    if (map[nextR][nextC] == '.') {
        map[monsterR][monsterC] = '.';
        monsterR = nextR;
        monsterC = nextC;
        map[monsterR][monsterC] = 'M';
    } else if (map[nextR][nextC] == '@') {
        hp--;
        printf(">> 몬스터가 공격했습니다! (HP -1)\n");
        if (hp <= 0) gameOver = -1;
    }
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
        moveMonster();
    }

    if (gameOver == 1) {
        printf("\n축하합니다! 던전을 탈출했습니다! (최종 점수: %d)\n", score);
    } else if (gameOver == -1) {
        printf("\n체력이 모두 소진되었습니다. GAME OVER!\n");
    }

    return 0;
}