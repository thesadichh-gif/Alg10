//#include "stdafx.h"
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <queue>

using namespace std;

int** videlit_matr(int n) {
    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)calloc(n, sizeof(int));
    }
    return G;
}

void ochist_matr(int** G, int n) {
    if (G == NULL) return;
    for (int i = 0; i < n; i++) {
        free(G[i]);
    }
    free(G);
}

int** sozd_matr(int n, int ver, int vzvesh, int orient) {
    int** G = videlit_matr(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;

            if (!orient) {
                if (j > i && rand() % 100 < ver) {
                    int ves = vzvesh ? (1 + rand() % 9) : 1;
                    G[i][j] = ves;
                    G[j][i] = ves;
                }
            }
            else {
                if (rand() % 100 < ver) {
                    int ves = vzvesh ? (1 + rand() % 9) : 1;
                    G[i][j] = ves;
                }
            }
        }
    }
    return G;
}

void vivod_matr(int** G, int n) {
    printf("\nМатрица смежности (%dx%d):\n     ", n, n);
    for (int j = 0; j < n; j++) {
        printf("v%-3d", j);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("v%-3d ", i);
        for (int j = 0; j < n; j++) {
            printf("%-4d", G[i][j]);
        }
        printf("\n");
    }
}

void bfs_rasst(int start, int n, int** G, int* dist) {
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }

    queue<int> Q;
    Q.push(start);
    dist[start] = 0;

    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();

        for (int i = 0; i < n; i++) {
            if (G[v][i] > 0 && (dist[i] == -1 || dist[v] + G[v][i] < dist[i])) {
                dist[i] = dist[v] + G[v][i];
                Q.push(i);
            }
        }
    }
}

void vivod_rasst(int start, int n, int* dist) {
    printf("\nВектор расстояний от вершины v%d:\n", start);
    for (int i = 0; i < n; i++) {
        if (dist[i] == -1) {
            printf("  До вершины v%-2d: нет пути (-1)\n", i);
        }
        else {
            printf("  До вершины v%-2d: расстояние = %d\n", i, dist[i]);
        }
    }
}

void analiz_metrik(int n, int** G) {
    int* eksc = (int*)malloc(n * sizeof(int));
    int** vse_rasst = (int**)malloc(n * sizeof(int*));

    for (int i = 0; i < n; i++) {
        vse_rasst[i] = (int*)malloc(n * sizeof(int));
        bfs_rasst(i, n, G, vse_rasst[i]);
    }

    if (n <= 15) {
        printf("\nМатрица расстояний D[i][j]:\n     ");
        for (int j = 0; j < n; j++) printf("v%-3d", j);
        printf("\n");
        for (int i = 0; i < n; i++) {
            printf("v%-3d ", i);
            for (int j = 0; j < n; j++) {
                if (vse_rasst[i][j] == -1) printf("%-4s", "-");
                else printf("%-4d", vse_rasst[i][j]);
            }
            printf("\n");
        }
    }

    printf("\nЭксцентриситеты вершин:\n");
    for (int i = 0; i < n; i++) {
        int max_d = 0;
        for (int j = 0; j < n; j++) {
            if (i != j && vse_rasst[i][j] > max_d) {
                max_d = vse_rasst[i][j];
            }
        }
        eksc[i] = max_d;
        printf("  e(v%d) = %d\n", i, eksc[i]);
    }

    int rad = eksc[0];
    int diam = eksc[0];
    for (int i = 1; i < n; i++) {
        if (eksc[i] < rad) rad = eksc[i];
        if (eksc[i] > diam) diam = eksc[i];
    }

    printf("\nРадиус графа r(G) = %d\n", rad);
    printf("Диаметр графа D(G) = %d\n", diam);

    printf("Центральные вершины: { ");
    for (int i = 0; i < n; i++) {
        if (eksc[i] == rad) printf("v%d ", i);
    }
    printf("}\n");

    printf("Периферийные вершины: { ");
    for (int i = 0; i < n; i++) {
        if (eksc[i] == diam) printf("v%d ", i);
    }
    printf("}\n");

    for (int i = 0; i < n; i++) free(vse_rasst[i]);
    free(vse_rasst);
    free(eksc);
}

void zapusk_zadachi(int n, int ver, int vzvesh, int orient, int start) {
    int** G = sozd_matr(n, ver, vzvesh, orient);
    vivod_matr(G, n);

    int* dist = (int*)malloc(n * sizeof(int));
    bfs_rasst(start, n, G, dist);
    vivod_rasst(start, n, dist);
    free(dist);

    analiz_metrik(n, G);
    ochist_matr(G, n);
}

void test_metodichka() {
    int n = 6;
    int** G = videlit_matr(n);

    int prim[6][6] = {
        { 0, 2, 3, 0, 0, 1 },
        { 2, 0, 0, 5, 0, 0 },
        { 3, 0, 0, 0, 1, 0 },
        { 0, 5, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 0, 0 },
        { 1, 0, 0, 0, 0, 0 }
    };

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            G[i][j] = prim[i][j];
        }
    }

    vivod_matr(G, n);

    int dist[6];
    bfs_rasst(0, n, G, dist);
    vivod_rasst(0, n, dist);

    analiz_metrik(n, G);
    ochist_matr(G, n);
}

void zapusk_arg(int argc, char* argv[]) {
    printf("Передано аргументов: %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("  argv[%d] = %s\n", i, argv[i]);
    }

    int vzvesh = 1;
    int orient = 0;
    int n = 6;
    int ver = 40;
    int start = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-w") == 0 && i + 1 < argc) {
            vzvesh = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-d") == 0 && i + 1 < argc) {
            orient = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            n = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            ver = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-start") == 0 && i + 1 < argc) {
            start = atoi(argv[++i]);
        }
    }

    if (n <= 0) n = 6;
    if (start < 0 || start >= n) start = 0;

    printf("\nТип: %s, %s | n=%d, p=%d%%, start=v%d\n",
        vzvesh ? "взвешенный" : "невзвешенный",
        orient ? "ориентированный" : "неориентированный",
        n, ver, start);

    zapusk_zadachi(n, ver, vzvesh, orient, start);
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    if (argc > 1) {
        zapusk_arg(argc, argv);
        return 0;
    }

    int vibor;
    while (1) {
        printf("\n1 - Контрольный граф из методички (6 вершин)\n");
        printf("2 - Неориентированный взвешенный граф (Задания 1 и 2)\n");
        printf("3 - Ориентированный взвешенный граф (Задания 1.3* и 2)\n");
        printf("4 - Свои параметры графа\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        scanf("%d", &vibor);

        if (vibor == 0) break;

        if (vibor == 1) {
            test_metodichka();
        }
        else if (vibor == 2 || vibor == 3) {
            int n, ver, start;
            printf("Введите количество вершин и вероятность ребра (%%): ");
            scanf("%d %d", &n, &ver);
            printf("Введите стартовую вершину (0..%d): ", n - 1);
            scanf("%d", &start);
            if (start < 0 || start >= n) start = 0;

            zapusk_zadachi(n, ver, 1, (vibor == 3) ? 1 : 0, start);
        }
        else if (vibor == 4) {
            int n, ver, vzvesh, orient, start;
            printf("Взвешенный (1 - да, 0 - нет): ");
            scanf("%d", &vzvesh);
            printf("Ориентированный (1 - да, 0 - нет): ");
            scanf("%d", &orient);
            printf("Количество вершин и вероятность (%%): ");
            scanf("%d %d", &n, &ver);
            printf("Стартовая вершина (0..%d): ", n - 1);
            scanf("%d", &start);
            if (start < 0 || start >= n) start = 0;

            zapusk_zadachi(n, ver, vzvesh, orient, start);
        }
    }

    return 0;
}