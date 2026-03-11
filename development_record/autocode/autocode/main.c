#define _CRT_SECURE_NO_WARNINGS
#include "DC_M.h"
#include "rtwtypes.h"
#include <stdio.h>
void main() {
	FILE* fa;
	fa = fopen("DC_motor.txt", "w");
	double step = 0;
	int cnt = 2, k = 1;
	double e[201] = { 1,0 };
	double u[201] = { 1, };

	DC_M_initialize();
	step = 1;

	while (cnt != 200) {
		e[k] = step - DC_M_Y.Out1;
		u[k] = 1.05 * e[k] - 0.95 * e[k - 1] + u[k - 1];
		DC_M_U.In1 = u[k];
		DC_M_step();

		fprintf(fa, "%f\n", DC_M_Y.Out1);
		printf("result:%f\n", DC_M_Y.Out1);
		k++;
		cnt++;

	}
	DC_M_terminate();
}