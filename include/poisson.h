#ifndef POISSON_H
#define POISSON_H

/*

This code declares the poisson solving function and the field function

The first function will read rho, will ensure that phi = 0 at the bounds and compute phi at the interior nodes
using Thomas' Algorithm. Returns 0 on success, 1 if the grid has no interior node or if an allocation fails.

The second function will compute the field E from the potential on each node. 
 */


#include "grid.h"

int poisson_solve(struct grid *g); 

void field_from_potential(struct grid *g);


#endif 