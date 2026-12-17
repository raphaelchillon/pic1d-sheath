#include "grid.h"
#include <stdlib.h>
#include <stdio.h> 

/* 

Grid initialization : creates grid, initialize every value and verify that the values given for L, N_nodes aren't absurd.

*/
int grid_init(struct grid *g, double L, int N_node){
    if(L<=0.0){ //checking if L > 0
        free(g.n_e);
        free(g.n_i);
        free(g.rho);
        free(g.E);
        free(g.phi);
        fprintf(stderr, "Error: absurd value for L. L must be strictly superior to 0 while L = %f here\n", L);
        return 1
    }
    if(N_node<=1.0){ //checking if N_node > 1
        free(g.n_e);
        free(g.n_i);
        free(g.rho);
        free(g.E);
        free(g.phi);
        fprintf(stderr, "Error: absurd value for N_node. N_node must be superior to 2 while N_node = %f here\n", N_node);
        return 1
    }

    //Initialization of values 

    g.L = L;
    g.N_node = N_node;
    g.dx = L/(N_node-1);

    g.n_e = calloc(N_node, sizeof(double));
    g.n_i = calloc(N_node, sizeof(double));
    g.rho = calloc(N_node, sizeof(double));
    g.E = calloc(N_node, sizeof(double));
    g.phi = calloc(N_node, sizeof(double));

    return 0
    
}






void grid_free(struct grid *g){



}




