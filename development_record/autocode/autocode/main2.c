#define _CRT_SECURE_NO_WARNINGS

#include "PI_Controller.h"
#include "DC_Motor.h"
#include "rtwtypes.h"
#include <stdio.h>


void main()
{
    FILE* fa;
    fa = fopen("DC_Motor.txt", "w");
    double step = 0;
    int cnt = 2;
    int k = 1;
    double e[300] = { 0 };
    double u[300] = { 0 };

    DC_Motor_initialize();
    PI_Controller_initialize();
    step = 1;

    while (cnt != 300)
    {
        e[k] = step - DC_Motor_Y.Out1; // PI INPUT
        PI_Controller_U.In1 = e[k];
        PI_Controller_step();
        u[k] = PI_Controller_Y.Out1; // PI OUTPUT
        DC_Motor_U.In1 = u[k];
        DC_Motor_step();

        fprintf(fa, "%f\n", DC_Motor_Y.Out1);
        printf("result:%f\n", DC_Motor_Y.Out1);
        k++;
        cnt++;

    }


    DC_Motor_terminate();
    PI_Controller_terminate();
}
