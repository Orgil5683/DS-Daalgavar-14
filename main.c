#include "DS.h"

int uf_connected(WeightedUF *, int, int);

int main()
{
	int n, m;
	scanf("%d%d", &n, &m);

	WeightedUF uf;
	uf_init(&uf, n * n + 2);          // Нэмэлт 2 хийсвэр оройг нэмнэ.

	int TOP = n * n;                  // дээд мөрийн хийсвэр орой
	int BOTTOM = n * n + 1;           // доод мөрийн хийсвэр орой

	/* open[id] = 1 бол нүд нээлттэй */
	char *open = (char *) calloc(n * n, sizeof(char));

	/* Дээд, доод, зүүн, баруун хөршүүд */
	int dx[4] = {-1, 1, 0, 0};
	int dy[4] = {0, 0, -1, 1};

	int answer = -1;
	int step, k;

	for (step = 1; step <= m; step++) {
		int x, y;
		scanf("%d%d", &x, &y);

		int id = x * n + y;
		if (open[id])
			continue;             // аль хэдийн нээгдсэн нүд
		open[id] = 1;

		/* Дээд/доод мөр бол хийсвэр оройтой холбоно */
		if (x == 0)
			uf_union(&uf, id, TOP);
		if (x == n - 1)
			uf_union(&uf, id, BOTTOM);

		/* Нээлттэй хөршүүдтэй холбоно */
		for (k = 0; k < 4; k++) {
			int nx = x + dx[k];
			int ny = y + dy[k];
			if (nx < 0 || nx >= n || ny < 0 || ny >= n)
				continue;         // хүснэгтээс гарсан
			int nid = nx * n + ny;
			if (open[nid])
				uf_union(&uf, id, nid);
		}

		/* TOP, BOTTOM нэг олонлогт орвол систем нэвчинэ */
		if (uf_connected(&uf, TOP, BOTTOM)) {
			answer = step;
			break;
		}
	}

	printf("%d\n", answer);

	free(open);
	free(uf.id);
	free(uf.sz);
	return 0;
}
