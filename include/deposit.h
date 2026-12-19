#ifndef DEPOSIT_H
#define DEPOSIT_H

/*

This code declares two main function : 

    - the deposit of a specified specie to a target density array from a grid: 'deposit'.
    - the computation of the total charge density on each node: 'node_charge_density'.


 */



#include "particles.h"
#include "grid.h"



int deposit(const struct grid *g, double *n_target, const struct specie *s); 

void node_charge_density(struct grid *g); 

#endif 