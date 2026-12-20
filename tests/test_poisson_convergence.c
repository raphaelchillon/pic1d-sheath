#include "poisson.h"
#include "grid.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*

CONVERGENCE TESTING OF POISSON

*/

double max(const double *p, int size);     


int main(void){

    struct grid g; 
    

    int N_values[6] = {11,21,41,81,161,321}; //different values for the grid to test the error  
    int N_values_size = sizeof(N_values)/sizeof(N_values[0]);


    printf("#dx                 error phi           error E \n");


    for(int i =0; i<N_values_size; i++){


        //Computing the parameters

        if (grid_init(&g, 4.0, N_values[i])) {

            fprintf(stderr, "Convergence Test: FAIL (grid_init failed) \n");
            return 1;

        }


    
        double local_error_phi[g.N_node];
        double local_error_E[g.N_node];

        //Initialization

        for(int j=0; j<g.N_node;j++){

            g.rho[j]=sin(j*g.dx*M_PI/g.L);

        } 

        //Regular solving

        if (poisson_solve(&g) != 0) {

            fprintf(stderr,"Convergence Test: FAIL (poisson_solve failed) \n");
            grid_free(&g);
            return 1;

        }; 

        field_from_potential(&g);

        //computing the error with the theoretical solution

        for(int j=0; j<g.N_node;j++){

            local_error_E[j] = fabs(-cos(j*g.dx*M_PI/g.L)*(g.L/M_PI) - g.E[j]);
            local_error_phi[j] = fabs(sin(j*g.dx*M_PI/g.L)*(g.L/M_PI)*(g.L/M_PI) - g.phi[j]);
        }


        //Printing the dx and the errors on E/phi

        printf("%e       %e      %e \n", g.dx, max(local_error_phi,g.N_node), max(local_error_E,g.N_node));


        grid_free(&g);
    
        
    }    

    return 0;
}


double max(const double *p, int size){

    double max=p[0];
    for(int i=0; i<size; i++){

        if(p[i]>max){   
            max=p[i];   
            }

    }

    return max;

}  