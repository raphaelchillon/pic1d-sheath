#include "grid.h"
#include <stdio.h>

/* 

GRID TESTING

*/



int main(void){

    struct grid g; 

    int value = grid_init(&g,4.0,5); //initialization with L = 4, N_node = 5
    printf("dx : %f, g.n_e[2] : %f, return value : %d \n", g.dx, g.n_e[2], value);
    grid_free(&g);

    int value_2 = grid_init(&g, 4.0, 1);
    printf("return value : %d \n", value_2);


    return 0;
}