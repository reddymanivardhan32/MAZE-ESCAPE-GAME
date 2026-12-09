
#include <stdio.h>
#include <stdlib.h>

#define ROWS 7
#define COLS 11

char maze[ROWS][COLS + 1] = {
    "###########",
    "#S..#....E#",
    "#.#.#.##..#",
    "#.#...#...#",
    "#.###.#.#.#",
    "#.........#",
    "###########"
};

int startR = 1, startC = 1;
int endR = 1, endC = 9;

int dr[] = {1, -1, 0, 0};
int dc[] = {0, 0, 1, -1};
char moves[] = {'S', 'W', 'D', 'A'};

void displayMaze(int pr, int pc) {
    int i, j;

    printf("\n");

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == pr && j == pc)
                printf("@ ");
            else
                printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void manualMode() {
    int r = startR, c = startC;
    int steps = 0;
    char key;

    while (1) {
        displayMaze(r, c);

        printf("\nSteps: %d", steps);
        printf("\nMove (W=Up, S=Down, A=Left, D=Right, Q=Quit): ");

        scanf(" %c", &key);

        if (key == 'Q' || key == 'q') {
            printf("\nGame exited!\n");
            break;
        }

        int nr = r, nc = c;

        if (key == 'W' || key == 'w')
            nr--;
        else if (key == 'S' || key == 's')
            nr++;
        else if (key == 'A' || key == 'a')
            nc--;
        else if (key == 'D' || key == 'd')
            nc++;
        else {
            printf("Invalid key!\n");
            continue;
        }

        if (nr >= 0 && nr < ROWS &&
            nc >= 0 && nc < COLS &&
            maze[nr][nc] != '#') {

            r = nr;
            c = nc;
            steps++;

            if (r == endR && c == endC) {
                displayMaze(r, c);
                printf("\nCongratulations! You escaped the maze!");
                printf("\nTotal Steps: %d\n", steps);
                break;
            }
        } else {
            printf("You cannot move through a wall!\n");
        }
    }
}

void bfsMode() {
    int qr[ROWS * COLS], qc[ROWS * COLS];
    int visited[ROWS][COLS] = {0};
    int parentR[ROWS][COLS];
    int parentC[ROWS][COLS];

    int front = 0, rear = 0;
    int i, r, c;

    qr[rear] = startR;
    qc[rear] = startC;
    rear++;

    visited[startR][startC] = 1;

    while (front < rear) {
        r = qr[front];
        c = qc[front];
        front++;

        if (r == endR && c == endC)
            break;

        for (i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < ROWS &&
                nc >= 0 && nc < COLS &&
                maze[nr][nc] != '#' &&
                !visited[nr][nc]) {

                visited[nr][nc] = 1;

                parentR[nr][nc] = r;
                parentC[nr][nc] = c;

                qr[rear] = nr;
                qc[rear] = nc;
                rear++;
            }
        }
    }

    if (!visited[endR][endC]) {
        printf("\nNo path found!\n");
        return;
    }

    char path[ROWS * COLS];
    int length = 0;

    r = endR;
    c = endC;

    while (r != startR || c != startC) {
        int pr = parentR[r][c];
        int pc = parentC[r][c];

        if (r == pr + 1)
            path[length++] = 'S';
        else if (r == pr - 1)
            path[length++] = 'W';
        else if (c == pc + 1)
            path[length++] = 'D';
        else
            path[length++] = 'A';

        r = pr;
        c = pc;
    }

    printf("\nShortest Path: ");

    for (i = length - 1; i >= 0; i--)
        printf("%c ", path[i]);

    printf("\nMinimum Steps: %d\n", length);
    printf("\nCongratulations! Shortest path found using BFS!\n");
}

int main() {
    int choice;

    printf("================================\n");
    printf("        MAZE ESCAPE GAME\n");
    printf("================================\n");

    printf("\n1. Manual Mode");
    printf("\n2. Automatic Shortest Path (BFS)");
    printf("\n3. Exit");

    printf("\n\nEnter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            manualMode();
            break;

        case 2:
            bfsMode();
            break;

        case 3:
            printf("\nThank you for playing!\n");
            break;

        default:
            printf("\nInvalid choice!\n");
    }

    return 0;
}
