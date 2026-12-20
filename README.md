# 1D electrostatic particle-in-cell simulation of plasma sheath formation

This code simulates a plasma bounded by two grounded, absorbing walls,
using the particle-in-cell (PIC) method. It is written in C.

The goal is to study how a sheath forms in front of each wall and to
compare the results with sheath theory.


**Status:** work in progress - milestone 2 of 6 done.

## Roadmap

- [x] **1. Particle pusher** - leapfrog scheme, validated on a uniform field and a harmonic potential ([docs/numerics.md](docs/numerics.md))
- [x] **2. Charge deposition and Poisson solver** - particles to grid, then potential and field on the grid, validated against analytical solutions and a convergence study ([docs/numerics.md](docs/numerics.md))
- [ ] **3. Field interpolation** - grid to particles
- [ ] **4. Full PIC loop** - absorbing walls and reinjection of an electron–ion pair at the centre for each lost electron
- [ ] **5. Sheath formation** - potential profile and comparison with sheath theory
- [ ] **6. Convergence study of the full simulation** - sensitivity to the time step, grid spacing and number of particles

## Repository structure

    include/   headers: particle and species structures, pusher, grid, deposition and Poisson interfaces
    src/       numerical modules (pusher, grid, deposit, poisson)
    tests/     validation tests against analytical solutions
    scripts/   post-processing and figures (Python)
    docs/      physical model, numerical methods, validation figures

## Build and run

Requirements: gcc, make, Python 3 with numpy and matplotlib.

    make            # build the tests
    make test       # run them, outputs in output/
    make figures    # plot the figures, saved in output/

## Documentation

- [Physical model and normalization](docs/model.md)
- [Numerical methods and validation](docs/numerics.md)

## References

- C. K. Birdsall and A. B. Langdon, *Plasma Physics via Computer Simulation*, IOP Publishing (1991).