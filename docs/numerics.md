# Numerical methods

All quantities are normalized (see [model.md](model.md)): $`x`$ in $`\lambda_D`$, $`v`$ in $`v_{th}`$, $`t`$ in $`1/\omega_p`$, $`E`$ in $`E_0 = k_B T_e/(e\lambda_D)`$, $`n`$ in $`n_0`$, $`\rho`$ in $`e n_0`$.

## 1. Time integration: the leapfrog scheme

The equations of motion of a particle of charge $`q`$ and mass $`m`$ are

$$\frac{dv}{dt} = \frac{q}{m}E, \qquad \frac{dx}{dt} = v.$$

They are integrated with the leapfrog scheme. Positions are known at integer times $`t^n = n\Delta t`$, velocities at half-integer times $`t^{n+1/2} = (n+1/2)\Delta t`$:

```
time :   n-1/2      n       n+1/2      n+1
x    :             x^n                 x^{n+1}
v    :  v^{n-1/2}          v^{n+1/2}
```

Each time step first updates the velocity with the field at time $`n`$, then the position with the new velocity:

$$v^{n+1/2} = v^{n-1/2} + \Delta t \frac{q}{m}E^n, \qquad x^{n+1} = x^n + \Delta t  v^{n+1/2}.$$

The scheme has the same cost as the explicit Euler scheme (one field evaluation per step). Furthermore, let's proceed to the comparison with the explicit Euler scheme.

Using Taylor, we can use $`x(t+\Delta t) = x(t) + \Delta t v(t) + \frac{\Delta t^2}{2} a(t) + \dots`$

Euler uses $`x(t+\Delta t) = x(t) + \Delta t v(t)`$ and is thus making a $`O(\Delta t^2)`$ error on each step. Leapfrog is using $`x(t+\Delta t) = x(t) + \Delta t v(t+\Delta t/2)`$.

Now, $`v(t+\Delta t/2) = v(t) + \frac{\Delta t}{2} a(t) + \frac{\Delta t^2}{8} \frac{da}{dt} + \dots`$ Thus, we have $`x(t+\Delta t) = x(t) + \Delta t v(t) + \frac{\Delta t^2}{2} a(t) + \frac{\Delta t^3}{8} \frac{da}{dt} + \dots`$

Because the leapfrog is using $`x(t+\Delta t) = x(t) + \Delta t v(t) + \frac{\Delta t^2}{2} a(t)`$, it is making a $`O(\Delta t^3)`$ error on each step. The leapfrog scheme is then more accurate than the Euler scheme, as it is a second order scheme. Indeed, reaching a time $`t`$ takes $`t/\Delta t`$ steps, so the error per step adds up to $`O(\Delta t^2)`$ at the end for the leapfrog (second order), and $`O(\Delta t)`$ for Euler (first order).


**Initialization.** Initial conditions give $`x^0`$ and $`v^0`$ at the same time. The velocity is set back by half a step before the first push (`velocity_setback` in `src/pusher.c`):

$`v^{-1/2} = v^0 - \frac{\Delta t}{2}\frac{q}{m}E^0.`$

**Energy diagnostic.** Since $`x`$ and $`v`$ are not known at the same time, the energy at time $`n`$ uses the average of the two surrounding velocities:

$`\mathcal{E}^n = \frac{1}{2} m \left(\frac{v^{n-1/2} + v^{n+1/2}}{2}\right)^2 + U(x^n)`$, where $`U = x^2/2`$ for the harmonic test.

## 2. Stability analysis

Consider an electron ($`q/m = -1`$) in the field $`E = x`$, i.e. $`\ddot{x} = -x`$, the normalized plasma oscillation. The scheme reads

$$v^{n+1/2} = v^{n-1/2} - \Delta t  x^n, \qquad x^{n+1} = x^n + \Delta t  v^{n+1/2}.$$

Writing $`\Delta t  v^{n+1/2} = x^{n+1} - x^n`$ and $`\Delta t  v^{n-1/2} = x^n - x^{n-1}`$, the velocity can be eliminated:

$$x^{n+1} - (2 - \Delta t^2) x^n + x^{n-1} = 0.$$

Looking for solutions $`x^n = r^n`$ gives the characteristic equation

$$r^2 - (2 - \Delta t^2) r + 1 = 0,$$

whose discriminant is $`D = (2-\Delta t^2)^2 - 4 = \Delta t^2(\Delta t^2 - 4)`$ and whose roots satisfy $`r_1 r_2 = 1`$.

- If $`\Delta t < 2`$: $`D < 0`$, the roots are complex conjugates. Since $`r_1 r_2 = |r_1|^2 = 1`$, both have modulus 1: the numerical solution oscillates with constant amplitude. The scheme is **stable**.
- If $`\Delta t > 2`$: $`D > 0`$, the roots are real. Their sum $`2 - \Delta t^2`$ is negative and their product is 1, so both are negative and one has modulus greater than 1: the solution grows exponentially while changing sign at every step. The scheme is **unstable**.

The stability condition is therefore, in physical units,

$$\omega_p \Delta t < 2.$$

However, accuracy requires much smaller steps, and this is well represented with Figure 1 : 

![Stability test for dt = 1.99 and dt = 2.1, Harmonic oscillations](figures/stability_dt1.99_vs_2.1.png)


*Figure 1 - Top: the energy stays bounded, but oscillates far from the theoretical value (up to about 50 times). Bottom: the energy is clearly unstable and grows exponentially. Obtained by setting `dt` by hand in `tests/test_pusher_harmonic.c`.*

## 3. Validation

The pusher is validated on test particles in prescribed fields: the particles feel the field but do not create it. This checks the pusher alone, before the self-consistent field (charge deposition and Poisson solver) is added.

### 3.1 Uniform field

One electron starts at $`x_0 = 0`$ with $`v_0 = 1`$ in a uniform field $`E = 1`$, with $`\Delta t = 0.1`$ (`tests/test_pusher_uniform.c`). The exact solution is the parabola $`x(t) = x_0 + v_0 t - t^2/2`$.

The leapfrog matches it to round-off ($`\sim 10^{-16}`$): for a constant force, the scheme is exact.

![Leapfrog on the uniform test, dt = 0.1](figures/leapfrog_uniform_dt0.1.png)


*Figure 2 - Top: the leapfrog has the exact theoretical position. This is due to the successive derivatives of the acceleration being 0, thus, the leapfrog is exactly the Taylor identity. Bottom: the leapfrog matches the results to round-off (around $`10^{-16}`$), which slowly accumulates with the number of operations.*

### 3.2 Harmonic potential

Three electrons start at $`x_0 = 0.5,\ 1,\ 2`$ with $`v_0 = 1`$ in the field $`E = x`$, and are followed for 100 periods with $`\Delta t = 0.1`$ (`tests/test_pusher_harmonic.c`). The exact solution is $`x(t) = x_0\cos t + v_0 \sin t`$, with constant energy $`\mathcal{E} = (v_0^2 + x_0^2)/2`$.

We can also take a step back and compare it to Euler's scheme :

$$v^{n+1} = v^{n} - \Delta t\, x^n, \qquad x^{n+1} = x^n + \Delta t\, v^{n} \tag{1}$$

Thus, using the expression of the energy $`\mathcal{E}^{n+1} = \big((v^{n+1})^2 + (x^{n+1})^2\big)/2`$ with (1) :

$$(v^n - \Delta t\, x^n)^2 + (x^n + \Delta t\, v^n)^2 = (1 + \Delta t^2)\big((v^n)^2 + (x^n)^2\big),$$

since the cross terms $`-2\Delta t\, x^n v^n`$ and $`+2\Delta t\, x^n v^n`$ cancel. Hence $`\mathcal{E}^{n+1} = (1 + \Delta t^2)\,\mathcal{E}^{n}`$.

After n steps, the energy has been multiplied by $`(1 + \Delta t^2)^n`$, thus resulting in *numerical heating*. For $`\Delta t = 0.1`$ over 100 periods ($`n \approx 6300`$ steps), this factor reaches about $`10^{27}`$. Euler is unstable for every $`\Delta t > 0`$, whereas the leapfrog keeps the energy bounded (Figure 3).




![Leapfrog on the harmonic test, dt = 0.1](figures/leapfrog_harmonic_dt0.1.png)

*Figure 3 - Particle 2 ($`x_0 = 1`$, $`v_0 = 1`$), $`\Delta t \omega_p = 0.1`$. Top: the leapfrog keeps a constant amplitude, very close to the exact one, but gradually drifts ahead in phase. Bottom: the energy oscillates within about $`\pm 0.13`$ % of its exact value, with the same band after 100 periods as at the start: the error is bounded and does not drift. The energy oscillation comes from the leapfrog: at the turning points (v = 0), $`\mathcal{E}`$ is slightly above the theoretical value, because the numerical amplitude of x is slightly larger than the exact one (run make test and compare the maximum of x in output/harmonic.txt); at x = 0, the mean velocity is less than the theoretical one, so $`\mathcal{E}`$ is slightly below. Thus, $`\mathcal{E}`$ oscillates around the theoretical value, twice per period.*



## 4. Limitations

### 4.1 Phase error

For $`\Delta t < 2`$, the roots of the characteristic equation are complex conjugates of modulus 1, so they can be written $`r = e^{\pm i\theta}`$ for some angle $`\theta`$. Their sum is the opposite of the coefficient of $`r`$:

$$e^{i\theta} + e^{-i\theta} = 2\cos\theta = 2 - \Delta t^2 \quad\Longrightarrow\quad \cos\theta = 1 - \frac{\Delta t^2}{2}.$$

Since $`x^n`$ is real, combining the two solutions $`r^n = e^{\pm i n\theta}`$ gives

$$x^n = A\cos(n\theta + \varphi),$$

where $`A`$ and $`\varphi`$ are set by the initial conditions. The numerical phase therefore grows by $`\theta`$ at each step.

The exact solution is $`x(t) = A\cos(t + \varphi)`$. At the discrete times $`t^n = n\Delta t`$:

$$x(t^n) = A\cos(n\Delta t + \varphi),$$

so the exact phase grows by $`\Delta t`$ at each step. Both solutions keep a constant amplitude (the roots have modulus 1), and these amplitudes are very close; they mainly differ by their phase increment, $`\theta`$ instead of $`\Delta t`$.

To compare $`\theta`$ with $`\Delta t`$, expand $`\cos\Delta t = 1 - \frac{\Delta t^2}{2} + \frac{\Delta t^4}{24} - \dots`$ and write $`\theta = \Delta t + \varepsilon`$. To first order in $`\varepsilon`$,

$$\cos\theta \approx \cos\Delta t - \varepsilon\sin\Delta t \approx 1 - \frac{\Delta t^2}{2} + \frac{\Delta t^4}{24} - \varepsilon \Delta t.$$

Identifying with $`\cos\theta = 1 - \Delta t^2/2`$ gives

$$\varepsilon = \theta - \Delta t \approx \frac{\Delta t^3}{24} > 0.$$

The numerical solution turns slightly faster than the exact one. After $`n = t/\Delta t`$ steps, the phase error is

$$n \varepsilon \approx \frac{t \Delta t^2}{24},$$

which grows linearly in time and is second order in $`\Delta t`$. 


### 4.2 Stable does not mean accurate.

At $`\Delta t \omega_p = 1.99`$ the scheme is stable, yet the energy reaches about 50 times its exact value (Figure 1). Physical results require $`\omega_p \Delta t \ll 2`$.


### 4.3 Prescribed fields only. 

These tests do not involve the self-consistent field, which will be validated separately.



## 5. Charge deposition : the Cloud-In-Cell method. 

Let's consider a grid, extending from 0 to L. The idea is to subdivide the grid by steps of length $`\Delta x = L/(N_{node} - 1)`$. We will then use the deposition method, to go from particles' positions to their density at each node of the grid. This will then allow us to solve the Poisson equation on each node and to interpolate back the field in order to move the particles. The cycle then repeats. 


For the grid, we have a few useful values : 

- *N_node* for the number of nodes of our mesh ; 

- *W* for the weight of macroparticles by $`n_0`$ (ie the number of real particles in each macroparticle) ; It is necessary for the density to not depend on the number of macroparticles. Indeed, with the normalized formula $`W = \frac{L}{N_{macrop}}`$, if we double the number of macroparticles, the weight of each will decrease by half : thus, the total density will stay constant. 

- *n_specie* for the density of a species on a node ; 


### 5.1 CIC method

In this part, we will consider the particle to be of a size $`\Delta x`$. Each node will have a domain of action, where every part of a particle included in it will have an effect on the node. This domain will extend from $`X_{node} - \frac{\Delta x}{2}`$ to $`X_{node} + \frac{\Delta x}{2}`$ where $`X_{node}`$ is the abscissa of a node. 

Thus, to know which part of the particle positioned at x will be attributed to the node at its left, we need to calculate what is the shared length between the two. It brings us to $`X_{j} + \frac{\Delta x}{2} - ( x - \frac{\Delta x}{2})`$. However, $`X_j + \Delta x = X_{j+1}`$, so the shared length is now $`X_{j+1} - x`$ (distance between x and the j+1-th node). Since $`X_{j+1} - x = \Delta x - (x - X_j)`$, if we normalize the value with $`\Delta x`$, we now get the relative weight of a particle positioned at x on its left node : 

$$1 - a, \qquad a = \frac{x - X_j}{\Delta x}$$

where $`j= \left\lfloor \frac{x}{\Delta x} \right\rfloor`$. The rest of the particle, $`a`$, goes to the right node $`X_{j+1}`$.

We can now compute the density at each node with the formula

$$n_j = \frac{W}{l_j} \sum_{p} S_j(x_p)$$

where $`S_j(x_p)`$ is the fraction given by the particle $`p`$ to the node $`j`$ ($`1 - a`$, $`a`$ or 0) and $`l_j`$ is the length of the node. Using it, we get $`\tilde{\rho}_j = n_{i,j} - n_{e,j}`$. This will be useful for solving the Poisson equation.


We have a few points of interest : 


- The length of the nodes placed at x = 0 and x = L. These nodes count as half-cells with a length of $`\frac{\Delta x}{2}`$. If this wasn't the case, a uniform plasma would have a smaller density (0.5) at the bounds than at the middle (1) thus resulting in a contradiction. 

- Charge conservation : because we apply 1-a to the left node and a to the right node, each particle deposits exactly its charge on the two nodes. Thus, as the test number 4 states in `tests/test_deposit.c`, we have the equality $`\sum_j n_j l_j = N W`$, where $`l_j`$ is the length of the jth node. 

- Limit cases :
    1. a particle at x = L gives $`j = N_{node} - 1`$ : there is no node $`j+1`$, so the whole particle goes to the last node.
    2. if a particle is out of bounds, no computation shall be done : deposit sends an error message indicating the position and returns 1. In the full PIC loop, particles reaching the walls will be absorbed before the deposition, so a particle out of bounds at this stage means a bug elsewhere : this check is a safeguard.
    3. the target array is reset to zero at each call, since deposit will be called at every time step.


### 5.2 Validation of the CIC method

All tests use a grid with $`L = 4`$ and $`N_{node} = 5`$, so $`\Delta x = 1`$ and the nodes are at $`x = 0, 1, 2, 3, 4`$.


This deposit method was validated using 5 tests (`tests/test_deposit.c`) :

- one electron, positioned at x = 1.5. 

- two electrons, including one at x = L, to verify the boundary condition and half-cells condition. 

- 8 evenly spaced electrons, to verify the uniformity of the density.

- 1000 electrons, with random positions, to verify charge conservation. 

- one electron at x = 5, out of bounds, to check that deposit refuses it and returns 1. 

**All cases pass.** 


### 5.3 Other method considered 

We could have used the Nearest-Grid-Point (NGP) method. However, while this also conserves charge, it is much noisier when a particle's charge jumps from one node to another at the middle of each cell. We then chose not to use this one.


## 6. Poisson solver and electric field. 

### 6.1 Equation and boundary conditions

Using what we did regarding the normalization, our Poisson equation writes itself as : 

$$\frac{d^2\phi}{dx^2} = -\tilde{\rho}, \qquad \tilde{\rho} = n_i - n_e$$


Furthermore, we have two boundary conditions : $`\phi(0) = \phi(L) = 0`$. This is due to the two walls being grounded, as our model states in [model.md](model.md). 

Following this, this equation will only be used with interior nodes, as the boundary nodes are already known. 

### 6.2 Discretization


Using Taylor, we can write : 

$$\begin{aligned} \phi(x+\Delta x) &= \phi + \Delta x\,\phi' + \frac{\Delta x^2}{2}\phi'' + \frac{\Delta x^3}{6}\phi''' + \frac{\Delta x^4}{24}\phi'''' + \dots \\ \phi(x-\Delta x) &= \phi - \Delta x\,\phi' + \frac{\Delta x^2}{2} \phi'' - \frac{\Delta x^3}{6}\phi''' + \frac{\Delta x^4}{24}\phi'''' - \dots \end{aligned}$$


Thus, 

$$ \phi(x+\Delta x) + \phi(x-\Delta x) = 2 \phi + \Delta x^2 \phi'' + O(\Delta x^4)$$ 

We get : 

$$ \frac{\phi(x+\Delta x) + \phi(x-\Delta x) - 2\phi}{\Delta x^2} = \phi'' + O(\Delta x^2) \approx \phi''$$ 


Finally, $`\phi(x \pm \Delta x) = \phi_{j \pm 1}`$ at the node $`x = X_j`$. Combined with the Poisson equation, the following equation is verified on each interior node :

$$\frac{\phi_{j+1} - 2\phi_j + \phi_{j-1}}{\Delta x^2} = -\tilde{\rho}_j, \qquad j = 1, \dots, N_{node} - 2$$

with $`\phi_0 = \phi_{N_{node}-1} = 0`$. This gives $`N_{node} - 2`$ equations for $`N_{node} - 2`$ unknowns, with an error in $`O(\Delta x^2)`$.

This brings us to a matrix system, where $`N = N_{node}`$ :

$$
\begin{pmatrix}
-2 & 1 & & & \\
1 & -2 & 1 & & \\
 & \ddots & \ddots & \ddots & \\
 & & 1 & -2 & 1 \\
 & & & 1 & -2
\end{pmatrix}
\begin{pmatrix} \phi_1 \\ \phi_2 \\ \vdots \\ \phi_{N-3} \\ \phi_{N-2} \end{pmatrix}
= -\Delta x^2
\begin{pmatrix} \tilde{\rho}_1 \\ \tilde{\rho}_2 \\ \vdots \\ \tilde{\rho}_{N-3} \\ \tilde{\rho}_{N-2} \end{pmatrix}
$$

The matrix is tridiagonal : each equation only links a node to its two neighbours.

### 6.3 Thomas algorithm

The Thomas algorithm solves this system in two passes.

**Forward sweep.** We express each $`\phi_j`$ as a function of the next one, $`\phi_{j+1}`$. Suppose that the previous line gave $`\phi_{j-1} = p_{j-1}\,\phi_j + q_{j-1}`$. Substituting it into the equation of node $`j`$ and isolating $`\phi_j`$ gives $`\phi_j = p_j\,\phi_{j+1} + q_j`$, with :

$$p_j = \frac{1}{2 - p_{j-1}}, \qquad q_j = \frac{\Delta x^2\,\tilde{\rho}_j + q_{j-1}}{2 - p_{j-1}}$$

Since $`\phi_0 = 0`$, the chain starts with $`p_0 = q_0 = 0`$, and the sweep goes from $`j = 1`$ to $`j = N-2`$.

**Back substitution.** At the last interior node, $`\phi_{N-1} = 0`$ is known, so $`\phi_{N-2} = q_{N-2}`$. We then go back up with $`\phi_j = p_j\,\phi_{j+1} + q_j`$, from $`j = N-2`$ down to $`j = 1`$.

**Why this method rather than another ?**

- It is fast : the cost is $`O(N)`$ (one loop down, one loop up), whereas a Gaussian elimination on the full matrix costs $`O(N^3)`$. This matters, since Poisson is solved at every time step.
- It needs little memory : two arrays $`p`$ and $`q`$ instead of an $`N \times N`$ matrix that is almost entirely made of zeros.
- It is exact : it is a direct method. It thus gives the exact solution of the discrete system, up to round-off.
- It is stable here : let's suppose that $`0 \leq p_j < 1`$. Then $`2 - p_j`$ is between 1 and 2, so $`p_{j+1} = 1/(2 - p_j)`$ is between 1/2 and 1, and stays below 1. Because the initialization states that $`p_0 = 0`$, it is true by induction for all $`j`$ from 0 to $`N - 2`$ : we never divide by zero.

### 6.4 Electric field

Once $`\phi`$ is known on every node, we compute the electric field $`E = -\frac{d\phi}{dx}`$. As for the Poisson equation, we want a second order scheme everywhere.

**Interior nodes.** This time, we subtract the two Taylor expansions instead of adding them : the even terms ($`\phi`$ and $`\phi''`$) cancel, and we get

$$\phi(x+\Delta x) - \phi(x-\Delta x) = 2\Delta x\,\phi' + \frac{\Delta x^3}{3}\phi''' + O(\Delta x^5)$$

Dividing by $`2\Delta x`$, we get $`\phi' = \frac{\phi_{j+1} - \phi_{j-1}}{2\Delta x} + O(\Delta x^2)`$, thus :

$$E_j = -\frac{\phi_{j+1} - \phi_{j-1}}{2\Delta x}, \qquad j = 1, \dots, N-2$$

**Boundary nodes.** At the walls, there is a neighbour on one side only. The simplest formula, $`(\phi_1 - \phi_0)/\Delta x`$, is only first order : it would be the least accurate point of the code, exactly where the sheath forms. To stay second order, we use one more node. At $`x = 0`$ :

$$
\begin{aligned}
\phi_1 &= \phi_0 + \Delta x\,\phi' + \frac{\Delta x^2}{2}\phi'' + O(\Delta x^3) \\
\phi_2 &= \phi_0 + 2\Delta x\,\phi' + 2\Delta x^2\phi'' + O(\Delta x^3)
\end{aligned}
$$

Multiplying the first line by 4 and subtracting the second one cancels the $`\phi''`$ terms : $`4\phi_1 - \phi_2 = 3\phi_0 + 2\Delta x\,\phi' + O(\Delta x^3)`$. Thus :

$$E_0 = \frac{3\phi_0 - 4\phi_1 + \phi_2}{2\Delta x}$$

By symmetry (replacing $`\Delta x`$ by $`-\Delta x`$), at $`x = L`$ :

$$E_{N-1} = -\frac{3\phi_{N-1} - 4\phi_{N-2} + \phi_{N-3}}{2\Delta x}$$

Both formulas are second order, but their error constant is twice larger than the centered one ($`\frac{\Delta x^2}{3}\phi'''`$ instead of $`\frac{\Delta x^2}{6}\phi'''`$). This is implemented in `field_from_potential` (`src/poisson.c`).


### 6.5 Validation

All tests of `tests/test_poisson.c` use $`L = 4`$ and a tolerance of $`10^{-12}`$ :

- $`\tilde{\rho} = 0`$, $`N = 5`$ : $`\phi`$ must be 0 everywhere.

- $`\tilde{\rho} = 1`$, $`N = 5`$ : $`\phi = (0,\ 1.5,\ 2,\ 1.5,\ 0)`$, computed by hand with the Thomas algorithm.

- $`\tilde{\rho} = 1`$, $`N = 9`$ ($`\Delta x = 0.5`$) : $`\phi`$ is compared to the exact solution $`\phi(x) = x(L - x)/2`$. Since $`\Delta x \neq 1`$, this test checks the $`\Delta x^2`$ factor of the second member.

- $`N = 2`$ : there is no interior node, so `poisson_solve` must refuse the grid and return 1.

- the electric field on the same grid as the third test, compared to $`E(x) = x - L/2`$ ($`-2`$ at $`x = 0`$, $`0`$ at the centre, $`+2`$ at $`x = L`$). This checks both the interior and the boundary formulas.

**All cases pass.**

**Why these tests are exact.** With $`\tilde{\rho} = 1`$, integrating $`\phi'' = -1`$ twice with $`\phi(0) = \phi(L) = 0`$ gives a parabola. Its third and fourth derivatives are zero, so all the error terms of our schemes ($`\phi'''`$ for the field, $`\phi''''`$ for Poisson) vanish : the schemes are exact, and the only remaining error is round-off ($`\sim 10^{-16}`$). These tests therefore check the implementation (any difference above $`10^{-12}`$ is a bug), but they cannot prove that the schemes are second order.

**Convergence study.** To measure the order, we need a solution whose derivatives do not vanish. We take $`\tilde{\rho}(x) = \sin(\pi x / L)`$ (`tests/test_poisson_convergence.c`), for four reasons :

- all its derivatives are non-zero, so the error is not zero and can be measured ;

- the exact solution is easy to find, since differentiating a sine twice gives a sine : $`\phi(x) = (L/\pi)^2 \sin(\pi x/L)`$ and $`E(x) = -(L/\pi)\cos(\pi x/L)`$ ;

- it satisfies the boundary conditions by itself, since $`\sin(0) = \sin(\pi) = 0`$ ;

- its derivatives are all bounded, so the Taylor expansions hold and the error behaves as $`C\,\Delta x^2`$.

We solve on six grids, from $`N = 11`$ to $`N = 321`$ ($`\Delta x`$ from 0.4 to 0.0125, divided by 2 each time), and measure the maximum error on $`\phi`$ and on $`E`$. If the error is $`C\,\Delta x^2`$, then $`\log(\text{error}) = \log C + 2\log \Delta x`$ : on a log-log plot, the points must follow a line of slope 2.

![Convergence of the Poisson solver and of the electric field](figures/poisson_convergence_sinus.png)

*Figure 4 - Maximum error on $`\phi`$ (top) and on $`E`$ (bottom) as a function of $`\Delta x`$. The dashed lines have a slope of 2 and start from the first point. The error is divided by 4 each time $`\Delta x`$ is divided by 2 : both schemes, including the boundary formulas for the field, are second order.*
