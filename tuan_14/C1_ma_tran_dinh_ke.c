#include <stdio.h>
#include <stdlib.h>

#define N 11

static const char *TEN_TINH[N + 1] = {
    "", "Ha noi", "Bac ninh", "Bac giang", "Uong bi", "Hai phong",
    "Hai duong", "Hung yen", "Phu ly", "Hoa binh", "Son tay", "Thai nguyen"
};

void themCanh(int A[N + 1][N + 1], int u, int v) {
    A[u][v] = 1;
    A[v][u] = 1;
}

void BFS_MaTran(int A[N + 1][N + 1], int start) {
    int visited[N + 1] = {0};
    int queue[N + 1];
    int front = 0, rear = 0;
    int firstPrint = 1;

    visited[start] = 1;
    queue[rear++] = start;

    printf("Thu tu duyet BFS (Ma tran ke) bat dau tu %s: ", TEN_TINH[start]);

    while (front < rear) {
        int u = queue[front++];
        if (!firstPrint) {
            printf(" -> ");
        }
        printf("%d (%s)", u, TEN_TINH[u]);
        firstPrint = 0;

        for (int v = 1; v <= N; v++) {
            if (A[u][v] == 1 && !visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
        }
    }
    printf("\n");
}

int main(void) {
    int A[N + 1][N + 1] = {0};

    /* D1..D13 */
    themCanh(A, 1, 6);  /* D1 */
    themCanh(A, 6, 7);  /* D2 */
    themCanh(A, 7, 8);  /* D3 */
    themCanh(A, 1, 8);  /* D4 */
    themCanh(A, 1, 9);  /* D5 */
    themCanh(A, 1, 10); /* D6 */
    themCanh(A, 1, 11); /* D7 */
    themCanh(A, 1, 2);  /* D8 */
    themCanh(A, 2, 3);  /* D9 */
    themCanh(A, 3, 4);  /* D10 */
    themCanh(A, 2, 4);  /* D11 */
    themCanh(A, 4, 5);  /* D12 */
    themCanh(A, 5, 6);  /* D13 */

    BFS_MaTran(A, 1);
    return 0;
}