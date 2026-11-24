#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void main()
{
	int nrMasini, nrZile, i, j, a[10][10];
	printf("Nr Masini: ");
	scanf("%d", &nrMasini);
	printf("Nr Zile: ");
	scanf("%d", &nrZile);
	for (i = 0;i < nrMasini;i++) {
		for (j = 0;j < nrZile;j++) {
			printf("Consumul de carburant pt Masina %d in Ziua %d : ", i, j);
			scanf("%d", &a[i][j]);
		}
	}

	for (i = 0;i < nrMasini;i++)
	{
		for (j = 0;j < nrZile;j++) {
			
		}
	}
}