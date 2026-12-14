
#include "DS.h"
 
void uf_init(WeightedUF *p_uf, int n)
{
	p_uf->N = n;
	p_uf->id = (int *) malloc(sizeof(int) * n);
	p_uf->sz = (int *) malloc(sizeof(int) * n);
	int i;
	for (i = 0; i < n; i++) {
		p_uf->id[i] = i;
		p_uf->sz[i] = 1;
	}
}
 
/* p оройн үндсийг олно (path compression ашиглана) */
int uf_find(WeightedUF *p_uf, int p)
{
	int root = p;
 
	/* 1-р алхам: үндсийг олох */
	while (root != p_uf->id[root])
		root = p_uf->id[root];
 
	/* 2-р алхам: замын бүх оройг шууд үндэс рүү заалгах */
	while (p != root) {
		int next = p_uf->id[p];
		p_uf->id[p] = root;
		p = next;
	}
 
	return root;
}
 
/* p, q хоёр нэг олонлогт байвал 1, үгүй бол 0 */
int uf_connected(WeightedUF *p_uf, int p, int q)
{
	return uf_find(p_uf, p) == uf_find(p_uf, q);
}
 
/* Жижиг модыг том модны доор залгана (weighted union by size) */
void uf_union(WeightedUF *p_uf, int p, int q)
{
	int rp = uf_find(p_uf, p);
	int rq = uf_find(p_uf, q);
 
	if (rp == rq)
		return;                 /* аль хэдийн нэг олонлогт байна */
 
	if (p_uf->sz[rp] < p_uf->sz[rq]) {
		p_uf->id[rp] = rq;
		p_uf->sz[rq] += p_uf->sz[rp];
	} else {
		p_uf->id[rq] = rp;
		p_uf->sz[rp] += p_uf->sz[rq];
	}
}

