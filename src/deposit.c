#include "deposit.h"
#include <stdio.h>


int deposit(const struct grid *g, double *n_target, const struct specie *sp){

    // Clearing the n_target array to avoid any accumulation due to previously computed density
    for(int i=0; i<g->N_node; i++) {

        n_target[i]=0;
    
    }

    //testing for absurd values for position 
    for(int i=0; i<sp->number; i++) {

        if (sp->p[i].x < 0 || sp->p[i].x > g->L){

            fprintf(stderr,"Particle %d out of bound : position must be included in [0,L] and it is set as %f \n", i, sp->p[i].x);
            return 1;
        }
    
    }

    

    // Deposit with CIC method for each particle
    for(int i=0; i<sp->number; i++) {

        int j = (int) ((sp->p)[i].x / g->dx) ; //computing the left node relative to the particle 

        double a = ( (sp->p)[i].x - (j*g->dx) ) * 1/g->dx; //relative distance to the j-node 

        if(j==(g->N_node-1)){ //Case j on the last node : impossible to have j+1  

            n_target[j] += (sp->W) * (1-a) ;

        } else { //Regular case

            n_target[j] += (sp->W)  * (1-a);
            n_target[j+1] += (sp->W) * (a);

        }

    }

    for(int i=0; i<g->N_node; i++) {

        n_target[i] = n_target[i] * (1/g->dx) ;
    
    }
    
    //Correction of the wall as their length is dx/2 

    n_target[0] = n_target[0] * 2 ;
    n_target[g->N_node -1] = n_target[g->N_node -1] * 2 ;
    

        

    return 0;
}



void node_charge_density(struct grid *g){

    for(int i =0; i<g->N_node;i++){

        g->rho[i] = g->n_i[i] - g->n_e[i];

    }

} 

