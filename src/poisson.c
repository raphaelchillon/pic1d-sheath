#include "poisson.h"
#include "grid.h"
#include <stdlib.h>
#include <stdio.h> 


int poisson_solve(struct grid *g){
    if(g->N_node<=2){

        fprintf(stderr,"No interior nodes: N_node must be > 2 and it is set as %d \n",g->N_node);
        return 1;

    }


    //Allocation of values: phi[i] = p[i] * phi[i+1] + q[i]

    double *p = calloc(g->N_node, sizeof(double));
    double *q = calloc(g->N_node, sizeof(double)); 

    if(p == NULL || q==NULL){

        fprintf(stderr,"Not enough memory for allocation \n");
        free(p);
        free(q);
        return 1;

    }

    //Descending and storing the values. 

    for(int i=0; i<g->N_node-2; i++){

        p[i+1]= 1/(2-p[i]); // p[i+1] = 1 / (2 - p[i]) 

        q[i+1]= (((g->dx)*(g->dx)) *g->rho[i+1] + q[i])/(2-p[i]); // q[i+1] = (dx^2 * rho[i+1] + q[i]) / (2 - p[i])

    }

    //We set the values for the boundary condition

    g->phi[0]=0;
    g->phi[g->N_node-1]=0;

    //Recalculating the values with phi[N_nodes - 1] = 0

    for(int i=g->N_node-2; i>0; i--){

        g->phi[i] = p[i]*g->phi[i+1] + q[i];

    }

    free(p);
    free(q);
    return 0; 
}