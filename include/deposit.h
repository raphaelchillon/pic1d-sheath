#ifndef DEPOSIT_H
#define DEPOSIT_H

/*

This code declares two main function : 

    - the deposit of a specified specie to a target array from a grid: 'deposit'.
    - the releasing of the grid (memory): 'grid_free'.


All quantities are in normalized units (see docs/model.md):
  length L             in Debye lengths, lambda_D (total length of the mesh)
  N_node               an integer representing the number of nodes. 
  length dx            in Debye lengths, lambda_D (length between two nodes)

For the arrays (with a size of N_nodes) : 


  density n_e, n_i     normalized by n_0 (density of electrons and ions)
  charge rho           in charge density, by e(n_0)
  E, phi               electric field & potential (normalized via docs\model.md)
 */



#include "particles.h"
#include "grid.h"

int deposit(struct grid *g, double *target, struct specie *s); 

int total_charge_density(struct grid *g); 

#endif 