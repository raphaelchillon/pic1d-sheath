#include "deposit.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* 

DEPOSIT TESTING

*/



int main(void){

    //First test : one electron in a grid with L = 4, 5 nodes, positionned in 1.5. 

    struct grid g; 

    grid_init(&g, 4.0,5); 

    struct specie electron; 
    electron.q = -1 ;
    electron.m = 1 ;
    electron.number = 1;
    electron.p = calloc(electron.number, sizeof(struct particle));

    electron.W = 1;

    (electron.p)[0].x = 1.5 ;

    double expected_values[5] = {0, 0.5, 0.5, 0, 0};

    int error_status = 0;

    deposit(&g, g.n_e,&electron); 

    for(int i=0; i<g.N_node; i++) {

        if(fabs(g.n_e[i] - expected_values[i]) > 1e-12){
            error_status=1;
            printf("node : %d; simulated value: %f ; expected_values[i]: %f \n ",i , g.n_e[i], expected_values[i]);

            }

    }

    if(error_status==1){printf("FAIL \n");
    } else {printf("PASS \n");}



    grid_free(&g);
    free(electron.p);

    return error_status;
}