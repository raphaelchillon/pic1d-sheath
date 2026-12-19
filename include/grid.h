#ifndef GRID_H
#define GRID_H 

/*

This code declares the structures for the grid and two main function : 

    - the initialization of the grid: 'grid_init'.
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



struct grid {

    double L; // total length of the simulation
    int N_node; //nodes number 
    double dx; //set once by the grid initialization


    double *n_e; //array of density of electrons at each node 
    double *n_i; //array of density of ions at each node 
    double *rho; //array of total charge at each node : e(n_i - n_e)
    double *E; //array of electric field at each node 
    double *phi; //array of electric potential at each node 


};

int grid_init(struct grid *g, double L, int N_node); 

void grid_free(struct grid *g); 

#endif
