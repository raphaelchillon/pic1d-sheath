# Numerical methods

All quantities are normalized (see [model.md](model.md)): $x$ in $\lambda_D$, $v$ in $v_{th}$, $t$ in $1/\omega_p$, $E$ in $E_0 = k_B T_e/(e\lambda_D)$.

## 1. Time integration: the leapfrog scheme

The equations of motion of a particle of charge $q$ and mass $m$ are

$$\frac{dv}{dt} = \frac{q}{m}E, \qquad \frac{dx}{dt} = v.$$

They are integrated with the leapfrog scheme. Positions are known at integer times $t^n = n\Delta t$, velocities at half-integer times $t^{n+1/2} = (n+1/2)\Delta t$:

```
time :   n-1/2      n       n+1/2      n+1
x    :             x^n                 x^{n+1}
v    :  v^{n-1/2}          v^{n+1/2}
```

Each time step first updates the velocity with the field at time $n$, then the position with the new velocity:

$$v^{n+1/2} = v^{n-1/2} + \Delta t\,\frac{q}{m}E^n, \qquad x^{n+1} = x^n + \Delta t\, v^{n+1/2}.$$

The scheme used the same cost as the explicit Euler scheme (one field evaluation per step). Furthermore, let's compare it to Euler. 

Using Taylor, we can use x(t+$\Delta t$) = x(t) + $\Delta t$ v(t) + $ \frac{\Delta t^2}{2}$ a(t) + ... 

Euler uses x(t+$\Delta t$) = x(t) + $\Delta t$ v(t) and is thus making a O(($\Delta t)^2 $ ) error on each step. Leapfrog is using x(t+$\Delta t$) = x(t) + $\Delta t$ v(t+$\Delta t$/2). 

Or, v(t+$\Delta t$/2) = v(t) + $ \frac{\Delta t}{2}a(t) + $ $ \frac{\Delta t^2}{8} \times$ da/dt + ... . Thus, we have x(t+$\Delta t$) = x(t) + $\Delta t$ v(t) + $ \frac{\Delta t^2}{2}  \times $ a(t) + $ \frac{\Delta t^3}{8} \times$ da/dt + ... . 

Because the leapfrog is using x(t+$\Delta t$) = x(t) + $\Delta t$ v(t) + $ \frac{\Delta t^2}{2}  \times $ a(t), it is making a O(($\Delta t)^3$) error on each step. The leapfrog scheme is then more accurate than the Euler scheme, as it is a second order scheme. 



