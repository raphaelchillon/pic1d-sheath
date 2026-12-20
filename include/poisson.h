#ifndef POISSON_H
#define POISSON_H

/*

This code declares the poisson solving function. 

The function will read rho, will ensure that phi = 0 at the bounds and compute phi at the interior nodes
using Thomas' Algorithm. Returns 0 on success, 1 if the grid has no interior node or if an allocation fails.
 */


#include "grid.h"

int poisson_solve(struct grid *g); 


#endif 