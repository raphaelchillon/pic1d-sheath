#include "poisson.h"
#include "grid.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*

POISSON TESTING

*/

int compare_array(const double *simulated, const double *expected, int size);


int main(void){

    //First test : rho is a null-array. 

    struct grid g; //grid initialization with phi = 0
    if (grid_init(&g, 4., 5) != 0) {
        printf("Test 1: FAIL (grid_init failed) \n");
        return 1;
    }

    for(int i=0; i<g.N_node;i++){
        g.rho[i] = 0; 
    }

    if (poisson_solve(&g) != 0) {
        printf("Test 1: FAIL (poisson_solve failed) \n");
        grid_free(&g);
        return 1;
    }


    int error_status_local = 0;
    int error_status_global = 0;

    double expected_values[5] = {0.,0.,0.,0.,0.};


    error_status_local = compare_array(g.phi, expected_values, g.N_node);
    error_status_global += error_status_local;

    grid_free(&g);

    if(error_status_local==1){printf("Test 1: FAIL \n");
    } else {printf("Test 1: PASS \n");}





    //Second test : rho is uniform with the value 1. 

    struct grid g_2; //grid initialization with rho = 1
    if (grid_init(&g_2, 4., 5) != 0) {
        printf("Test 2: FAIL (grid_init failed) \n");
        return 1;
    }

    for(int i=0; i<g_2.N_node;i++){
        g_2.rho[i] = 1; 
    }

    if (poisson_solve(&g_2) != 0) {
        printf("Test 2: FAIL (poisson_solve failed) \n");
        grid_free(&g_2);
        return 1;
    }


    double expected_values_2[5] = {0.,1.5,2.,1.5,0.};


    error_status_local = compare_array(g_2.phi, expected_values_2, g_2.N_node);
    error_status_global += error_status_local;

    grid_free(&g_2);

    if(error_status_local==1){printf("Test 2: FAIL \n");
    } else {printf("Test 2: PASS \n");}


    return (error_status_global != 0);



}








// Comparing whether two array are the same: with a tolerance 1e-12

int compare_array(const double *simulated, const double *expected, int size){

    int error_status_compare = 0;

    for(int i=0; i<size; i++) {

        if((fabs(simulated[i] - expected[i]) > 1e-12)){

            error_status_compare=1;
            printf("node : %d; simulated value: %f ; expected_values[i]: %f \n ",i , simulated[i], expected[i]);

        }

    }

    return error_status_compare;

}
