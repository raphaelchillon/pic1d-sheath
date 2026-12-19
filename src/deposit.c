#include "deposit.h"
#include <stdio.h>


int deposit(const struct grid *g, double *n_target, const struct specie *sp){

    // Clearing the n_target array to avoid any heating due to previously computed density
    for(int i=0; i<g->N_node; i++) {

        n_target[i]=0;
    
    }

    //testing for absurd values for position 
    for(int i=0; i<sp->number; i++) {

        if (sp->p[i].x < 0 || sp->p[i].x > g->L){

            fprintf(stderr,"Particle %d out of bound : position must be included in [0,L] and it is set as %f", i, sp->p[i].x)
            return 1
        }
    
    }

    

    // Deposit with CIC method for each particle
    for(int i=0; i<sp->number; i++) {

        int j = (int) ((sp->p)[i].x / g->dx) ; //computing the left node relative to the particle 

        double a = ( (sp->p)[i].x - (j*g->dx) ) / (dx); //relative distance to the j-node 

        if(j==(g->N_node-1)){ //Case j on the last node : impossible to have j+1  

            n_target[j] += (sp->W) * (2/g->dx) * (1-a);

        } else if (j==0) { //Case j on the first node : we have a factor 1/2 on the mesh size

            n_target[j] += (sp->W) * (2/g->dx) * (1-a);
            n_target[j+1] += (sp->W) * (2/g->dx) * (a);


        } else { //Regular case

            n_target[j] += (sp->W) * (1/g->dx) * (1-a);
            n_target[j+1] += (sp->W) * (1/g->dx) * (a);


        }




        }

    return 0;
}



void node_charge_density(struct grid *g){



} 

