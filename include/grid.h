#ifndef GRID_H
#define GRID_H 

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
