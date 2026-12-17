#include "grid.h"
#include <stdlib.h>
#include <stdio.h> 

/* 

Grid initialization : creates grid, initialize every value and verify that the values given for L, N_nodes aren't absurd.

*/
int grid_init(struct grid *g, double L, int N_node){
    if(L<=0.0){ //checking if L > 0
        fprintf(stderr, "Error: absurd value for L. L must be strictly superior to 0 while L = %f here\n", L);
        grid_free(g)
        return 1;
    }

    if(N_node<=1){ //checking if N_node > 1
        fprintf(stderr, "Error: absurd value for N_node. N_node must be strictly superior to 1 while N_node = %d here\n", N_node);
        grid_free(g)
        return 1;
    }

    //Initialization of values 

    g->L = L;
    g->N_node = N_node;
    g->dx = L/(N_node-1);

    g->n_e = calloc(N_node, sizeof(double));
    g->n_i = calloc(N_node, sizeof(double));
    g->rho = calloc(N_node, sizeof(double));
    g->E = calloc(N_node, sizeof(double));
    g->phi = calloc(N_node, sizeof(double));


    //checking whether the pointers work

    if (g->n_e == NULL || g->n_i == NULL || g->rho == NULL || g->E == NULL || g->phi == NULL)
            {  
            fprintf(stderr,"Error : not enough memory\n");
            grid_free(g)
            return 1;
            } 

    return 0;
    
}






void grid_free(struct grid *g){ 

    free(g->n_e);
    g->n_e = NULL; 
    free(g->n_i);
    g->n_i = NULL; 
    free(g->rho);
    g->rho = NULL; 
    free(g->E);
    g->E = NULL; 
    free(g->phi);
    g->phi = NULL; 

}




