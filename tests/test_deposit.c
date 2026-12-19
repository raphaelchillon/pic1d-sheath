#include "deposit.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*

DEPOSIT TESTING

*/


//Comparison function between two same-size arrays.

int compare_array(const double *simulated, const double *expected, int size);

//Deposit test case : electrons at the given positions, in a grid with L = 4 and 5 nodes.

int run_deposit_case(const char *name, const double *positions, int number, double W, const double *expected);

//Charge conservation with random positions : sum of n_j * l_j must equal N * W.

int run_conservation_case(int number);

//Particle out of the domain : deposit must refuse it and return 1.

int run_out_of_domain_case(void);


int main(void){

    int error_status = 0;

    //First test : one electron positionned at x = 1.5 (CIC weighting).

    double positions_1[1] = {1.5};
    double expected_1[5] = {0, 0.5, 0.5, 0, 0};
    error_status += run_deposit_case("Test 1 (one particle)", positions_1, 1, 1, expected_1);

    //Second test : electrons in 0.25 and on the wall x = L (half cells at the walls).

    double positions_2[2] = {0.25, 4.0};
    double expected_2[5] = {1.5, 0.25, 0, 0, 2};
    error_status += run_deposit_case("Test 2 (walls)", positions_2, 2, 1, expected_2);

    //Third test : 8 evenly spaced electrons, W = L/N = 0.5 (uniform plasma).

    double positions_3[8] = {0.25, 0.75, 1.25, 1.75, 2.25, 2.75, 3.25, 3.75};
    double expected_3[5] = {1, 1, 1, 1, 1};
    error_status += run_deposit_case("Test 3 (uniform plasma)", positions_3, 8, 0.5, expected_3);

    //Fourth test : charge conservation with 1000 electrons at random positions.

    error_status += run_conservation_case(1000);

    //Fifth test : one electron at x = 5, outside [0, 4] (the error message is expected).

    error_status += run_out_of_domain_case();

    return (error_status != 0);
}




int run_deposit_case(const char *name, const double *positions, int number, double W, const double *expected){

    struct grid g;

    grid_init(&g, 4.0,5);

    struct specie electron;
    electron.q = -1 ;
    electron.m = 1 ;
    electron.number = number;
    electron.p = calloc(electron.number, sizeof(struct particle));

    electron.W = W;

    for(int i=0; i<number; i++) {

        (electron.p)[i].x = positions[i] ;

    }

    int error_status = 0;

    deposit(&g, g.n_e,&electron);

    error_status = compare_array(g.n_e, expected, g.N_node);

    if(error_status==1){printf("%s : FAIL \n", name);
    } else {printf("%s : PASS \n", name);}



    grid_free(&g);
    free(electron.p);

    return error_status;
}




int run_conservation_case(int number){

    struct grid g;

    grid_init(&g, 4.0,5);

    struct specie electron;
    electron.q = -1 ;
    electron.m = 1 ;
    electron.number = number;
    electron.p = calloc(electron.number, sizeof(struct particle));

    electron.W = g.L / number;

    srand(31); //fixed seed

    for(int i=0; i<number; i++) {

        (electron.p)[i].x = g.L * rand() / (double) RAND_MAX ; //random position in [0, L]

    }

    deposit(&g, g.n_e,&electron);

    double total = 0;

    for(int i=0; i<g.N_node; i++) {

        double length = g.dx;

        if(i==0 || i==g.N_node-1){ length = g.dx/2; } //half cells at the walls

        total += g.n_e[i] * length;

    }

    double expected_total = electron.number * electron.W; 

    int error_status = 0;

    if(fabs(total - expected_total) > 1e-12){

        error_status = 1;
        printf("total : %f ; expected total : %f \n", total, expected_total);

    }

    if(error_status==1){printf("Test 4 (charge conservation) : FAIL \n");
    } else {printf("Test 4 (charge conservation) : PASS \n");}



    grid_free(&g);
    free(electron.p);

    return error_status;
}




int run_out_of_domain_case(void){

    struct grid g;

    grid_init(&g, 4.0,5);

    struct specie electron;
    electron.q = -1 ;
    electron.m = 1 ;
    electron.number = 1;
    electron.p = calloc(electron.number, sizeof(struct particle));

    electron.W = 1;

    (electron.p)[0].x = 5.0 ;

    int returned_value = deposit(&g, g.n_e,&electron);

    int error_status = (returned_value != 1); //deposit must return 1 for a particle out of [0, L]

    if(error_status==1){printf("Test 5 (out of domain) : FAIL \n");
    } else {printf("Test 5 (out of domain) : PASS \n");}



    grid_free(&g);
    free(electron.p);

    return error_status;
}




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