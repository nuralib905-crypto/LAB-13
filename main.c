#include "DS.h"
#include "my_qsort.h"

int main()
{
	int n, m;
	scanf("%d%d", &n, &m);
	int i, x, y;
	Graph g;
	gr_init_graph(&g, n);
	for (i = 0; i < m; i++) {
		scanf("%d%d", &x, &y);
		gr_add_edge(&g, x, y);
	}

	int *cc = (int *) malloc(sizeof(int) * (n + 1));
	gr_connected_components(&g, cc);

	// өөрийн бичсэн quicksort-ыг дуудаж буурахаар эрэмбэлнэ.
	single_pivot_qsort(cc, 1, cc[0]);
    printf("%d\n", cc[0]);
	for (i = 1; i <= cc[0]; i++) {
                if (i > 1)
                        printf(" ");
                printf("%d", cc[i]);
        }
        printf("\n");
        for (i = 1; i <= n; i++) {
                while (g.adj[i].head != NULL)
                        l_pop_front(&g.adj[i]);
        }
        free(g.adj);
        free(cc);
	return 0;
}
