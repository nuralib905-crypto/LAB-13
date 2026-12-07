
#include "DS.h"

/*
  Графыг эхлүүлэх функц.
*/
void gr_init_graph(Graph *g, int n)
{
    int i;
    g->adj = (List *) malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

/*
  Гүний хайлтаар холбоост бүрдлүүдийг олох функц.
*/
void gr_connected_components(Graph *g, int *cc)
{
    cc[0] = 0;

    /* Энд функцийг хэрэгжүүл */
    int *visited = (int *)calloc(g->n + 1, sizeof(int));
    int *stack = (int *)malloc(sizeof(int) * (g->n + 1));
    int i;

    if (visited == NULL || stack == NULL) {
        free(visited);
        free(stack);
        return;
    }

    for (i = 1; i <= g->n; i++) {
        if (visited[i])
            continue;

        int top = 0;
        int count = 0;
        cc[0]++;
        visited[i] = 1;
        stack[top++] = i;

        while (top > 0) {
            int u = stack[--top];
            Elm *cur;
            count++;

            for (cur = g->adj[u].head; cur != NULL; cur = cur->next) {
                int v = cur->x;
                if (!visited[v]) {
                    visited[v] = 1;
                    stack[top++] = v;
                }
            }
        }
        cc[cc[0]] = count;
    }

    free(visited);
    free(stack);
}

/*
  Чиглэлгүй графт ирмэг нэмэх функц.
*/
void gr_add_edge(Graph *g, int x, int y)
{
    /* Энд функцийг хэрэгжүүл */
    if (x < 1 || x > g->n || y < 1 || y > g->n)
        return;
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);
    g->m++;
}
