#include "poisson.h"
#include "grid.h"
#include <stdlib.h>
#include <stdio.h> 


int poisson_solve(struct grid *g){
    if(g->N_node<=1){

        fprintf(stderr,"No interior nodes: N_node must be > 1 and it is set as %d",g->N_node);
        return 1;

    }

    //Allocation of values

    double *p = calloc(g->node, sizeof(double));
    double *p = calloc(g->node, sizeof(double)); 


    return 0; 
}