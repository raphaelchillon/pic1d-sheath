#ifndef DEPOSIT_H
#define DEPOSIT_H

/*

This code declares two main function : 

    - the deposit of a specified specie to a target array from a grid: 'deposit'.
    - the releasing of the grid (memory): 'grid_free'.


 */



#include "particles.h"
#include "grid.h"

int deposit(struct grid *g, double *target, struct specie *s); 

int total_charge_density(struct grid *g); 

#endif 