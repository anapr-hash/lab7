#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <locale.h>

struct Node {
    int vertex;
    struct Node* next;
};

void addToList(struct Node** head, int v) {
    struct Node* p = (struct Node*)malloc(sizeof(struct Node));
    p->vertex = v;
    p->next = *head;
    *head = p;
}

//задание 1
void dfsMatrix(int** g, int n, int* visited, int v) {
    visited[v] = 1;
    printf("%d ", v + 1);
    for (int i = 0; i < n; i++)
        if (g[v][i] == 1 && visited[i] == 0)
            dfsMatrix(g, n, visited, i);

}

//задание 3
void dfs(struct Node** lists, int* visited, int v) {
    visited[v] = 1;
    printf("%d ", v + 1);
    struct Node* p = lists[v];
    while (p != NULL) {
        if (visited[p->vertex] == 0)
            dfs(lists, visited, p->vertex);
        p = p->next;
    }
}

//задание 2
void bfs(struct Node** lists, int* visited, int start, int* queue) {
    int head = 0, tail = 0;
    int level = 0;
    queue[tail++] = start;
    visited[start] = 1;
    while (head < tail) {
        int count = tail - head;
        printf("Уровень %d: ", level);
        for (int k = 0; k < count; k++) {
            int v = queue[head++];
            printf("%d ", v + 1);
            struct Node* p = lists[v];
            while (p != NULL) {
                if (visited[p->vertex] == 0) {
                    visited[p->vertex] = 1;
                    queue[tail++] = p->vertex;
                }
                p = p->next;
            }
        }
        printf("\n");
        level++;
    }
}

int main() {
    int n, start, i, j;
    srand(time(NULL));
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    printf("Введите количество вершин: ");
    scanf_s("%d", &n);
    if (n <= 0) {
        printf("Вершина должна быть больше 0");
        return 1;
    }
    printf("Введите начальную вершину: ");
    scanf_s("%d", &start);
    if (n < start) {
        printf("Некорректно выбранная вершина");
        return 1;
    }
    start--;

    int** g = (int**)malloc(n * sizeof(int*));
    for (i = 0; i < n; i++)
        g[i] = (int*)calloc(n, sizeof(int));

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++) {
            g[i][j] = rand() % 2;
            g[j][i] = g[i][j];
        }

    printf("\nМатрица смежности:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%d ", g[i][j]);
        printf("\n");
    }

    struct Node** lists = (struct Node**)calloc(n, sizeof(struct Node*));
    for (i = 0; i < n; i++)
        for (j = n - 1; j >= 0; j--)
            if (g[i][j] == 1)
                addToList(&lists[i], j);

    printf("\nСписки смежности:\n");
    for (i = 0; i < n; i++) {
        printf("%d: ", i + 1);
        struct Node* p = lists[i];
        while (p != NULL) {
            printf("%d ", p->vertex + 1);
            p = p->next;
        }
        printf("\n");
    }

    int* visited = (int*)calloc(n, sizeof(int));
    int* queue = (int*)malloc(n * sizeof(int));

    printf("\nОбход в глубину (матрица): ");
    dfsMatrix(g, n, visited, start);
    printf("\n");

    for (i = 0; i < n; i++)
        visited[i] = 0;
    printf("Обход в глубину (списки): ");
    dfs(lists, visited, start);
    printf("\n");

    for (i = 0; i < n; i++)
        visited[i] = 0;
    printf("Обход с очередью (по уровням):\n");
    bfs(lists, visited, start, queue);

    return 0;
}