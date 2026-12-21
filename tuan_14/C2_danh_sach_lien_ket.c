#include <stdio.h>
#include <stdlib.h>

#define N 11

static const char *TEN_TINH[N + 1] = {
    "", "Ha noi", "Bac ninh", "Bac giang", "Uong bi", "Hai phong",
    "Hai duong", "Hung yen", "Phu ly", "Hoa binh", "Son tay", "Thai nguyen"
};

typedef struct Node {
    int VERTEX;
    struct Node *LINK;
} Node;

void chenDau(Node **head, int v) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {
        fprintf(stderr, "Loi cap phat bo nho\n");
        exit(EXIT_FAILURE);
    }
    p->VERTEX = v;
    p->LINK = *head;
    *head = p;
}

void themCanhDS(Node *V[N + 1], int u, int v) {
    chenDau(&V[u], v);
    chenDau(&V[v], u);
}

void BFS_DanhSach(Node *V[N + 1], int start) {
    int visited[N + 1] = {0};
    int queue[N + 1];
    int front = 0, rear = 0;
    int firstPrint = 1;

    visited[start] = 1;
    queue[rear++] = start;

    printf("Thu tu duyet BFS (Danh sach lien ket) bat dau tu %s: ", TEN_TINH[start]);

    while (front < rear) {
        int u = queue[front++];
        if (!firstPrint) {
            printf(" -> ");
        }
        printf("%d (%s)", u, TEN_TINH[u]);
        firstPrint = 0;

        for (Node *p = V[u]; p != NULL; p = p->LINK) {
            int w = p->VERTEX;
            if (!visited[w]) {
                visited[w] = 1;
                queue[rear++] = w;
            }
        }
    }
    printf("\n");
}

void giaiPhongDoThi(Node *V[N + 1]) {
    for (int i = 1; i <= N; i++) {
        Node *cur = V[i];
        while (cur != NULL) {
            Node *tmp = cur->LINK;
            free(cur);
            cur = tmp;
        }
        V[i] = NULL;
    }
}

int main(void) {
    Node *V[N + 1] = {NULL};

    /* Chen theo thu tu nguoc de danh sach co thu tu tang dan */
    themCanhDS(V, 1, 11); /* D7 */
    themCanhDS(V, 1, 10); /* D6 */
    themCanhDS(V, 1, 9);  /* D5 */
    themCanhDS(V, 1, 8);  /* D4 */
    themCanhDS(V, 1, 6);  /* D1 */
    themCanhDS(V, 1, 2);  /* D8 */
    themCanhDS(V, 2, 4);  /* D11 */
    themCanhDS(V, 2, 3);  /* D9 */
    themCanhDS(V, 3, 4);  /* D10 */
    themCanhDS(V, 4, 5);  /* D12 */
    themCanhDS(V, 5, 6);  /* D13 */
    themCanhDS(V, 6, 7);  /* D2 */
    themCanhDS(V, 7, 8);  /* D3 */

    BFS_DanhSach(V, 1);
    giaiPhongDoThi(V);
    return 0;
}