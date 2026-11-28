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





**Initialization.** Initial conditions give $x^0$ and $v^0$ at the same time. The velocity is set back by half a step before the first push (`velocity_setback` in `src/pusher.c`):

$$v^{-1/2} = v^0 - \frac{\Delta t}{2}\frac{q}{m}E^0.$$

**Energy diagnostic.** Since $x$ and $v$ are not known at the same time, the energy at time $n$ uses the average of the two surrounding velocities:

$$W^n = \frac{1}{2} m \left(\frac{v^{n-1/2} + v^{n+1/2}}{2}\right)^2 + U(x^n).$$

## 2. Stability analysis

Consider an electron ($q/m = -1$) in the harmonic field $E = x$, i.e. $\ddot{x} = -x$, the normalized plasma oscillation. The scheme reads

$$v^{n+1/2} = v^{n-1/2} - \Delta t\, x^n, \qquad x^{n+1} = x^n + \Delta t\, v^{n+1/2}.$$

Writing $\Delta t\, v^{n+1/2} = x^{n+1} - x^n$ and $\Delta t\, v^{n-1/2} = x^n - x^{n-1}$, the velocity can be eliminated:

$$x^{n+1} - (2 - \Delta t^2)\,x^n + x^{n-1} = 0.$$

Looking for solutions $x^n = r^n$ gives the characteristic equation

$$r^2 - (2 - \Delta t^2)\,r + 1 = 0,$$

whose discriminant is $D = (2-\Delta t^2)^2 - 4 = \Delta t^2(\Delta t^2 - 4)$ and whose roots satisfy $r_1 r_2 = 1$.

- **$\Delta t < 2$:** $D < 0$, the roots are complex conjugates. Since $r_1 r_2 = |r_1|^2 = 1$, both have modulus 1: the numerical solution oscillates with constant amplitude. The scheme is **stable**.
- **$\Delta t > 2$:** $D > 0$, the roots are real. Their sum $2 - \Delta t^2$ is negative and their product is 1, so both are negative and one has modulus greater than 1: the solution grows exponentially while changing sign at every step. The scheme is **unstable**.

The stability condition is therefore, in physical units,

$$\omega_p \Delta t < 2.$$

However, accuracy requires much smaller steps, and this is well represented with these two graphs : 

![Stability test for dt = 1.99 and dt = 2.1, Harmonic oscillations](figures/stability_dt1.99_vs_2.1.png)


*Figure 1 - Top: the leapfrog keeps oscillating around the theorical energy value. This is due to our mean velocity approximation : when the particle is at x = 0, its velocity is at a maximum, thus, the mean velocity is less than the theorical one, and so is W. When the particle is at its maximum position, the velocity is 0 and it's average value is the same. Thus, there is an oscillation. Bottom: the energy is clearly unstable, and diverges to + $\infty$. Obtained by setting `dt` by hand in `tests/test_pusher_harmonic.c`.*

## 3. Validation

The pusher is validated on test particles in prescribed fields: the particles feel the field but do not create it. This checks the pusher alone, before the self-consistent field (charge deposition and Poisson solver) is added.

### 3.1 Uniform field

One electron starts at $x_0 = 0$ with $v_0 = 1$ in a uniform field $E = 1$, with $\Delta t = 0.1$ (`tests/test_pusher_uniform.c`). The exact solution is the parabola $x(t) = x_0 + v_0 t - t^2/2$.

The leapfrog matches it to round-off ($\sim 10^{-16}$): for a constant force, the scheme is exact.

![Leapfrog on the uniform test, dt = 0.1](figures/leapfrog_uniform_dt0.1.png)


*Figure 2 - Top: the leapfrog has the exact theorical position. This is due to the successives derivatives of the acceleration being 0, thus, the leapfrog is exactly the taylor identity. Bottom: the leapfrog matches the results to round-off (around $10^{-16}$), thus, the error accumulates over time.*

### 3.2 Harmonic field

Three electrons start at $x_0 = 0.5,\ 1,\ 2$ with $v_0 = 1$ in the field $E = x$, and are followed for 100 periods with $\Delta t = 0.1$ (`tests/test_pusher_harmonic.c`). The exact solution is $x(t) = x_0\cos t + v_0 \sin t$, with constant energy $W = (v_0^2 + x_0^2)/2$.

![Leapfrog on the harmonic test, dt = 0.1](figures/leapfrog_harmonic_dt0.1.png)

*Figure 3 - Particle 2 ($x_0 = 1$, $v_0 = 1$), $\Delta t\,\omega_p = 0.1$. Top: the leapfrog keeps the exact amplitude but gradually drifts ahead in phase. Bottom: the energy oscillates within about $\pm 0.13\,\%$ of its exact value, with the same band after 100 periods as at the start: the error is bounded and does not drift.*



## 4. Limitations

### Phase error

For $\Delta t < 2$, the roots of the characteristic equation are complex conjugates of modulus 1, so they can be written $r = e^{\pm i\theta}$ for some angle $\theta$. Their sum is the opposite of the coefficient of $r$:

$$e^{i\theta} + e^{-i\theta} = 2\cos\theta = 2 - \Delta t^2 \quad\Longrightarrow\quad \cos\theta = 1 - \frac{\Delta t^2}{2}.$$

Since $x^n$ is real, combining the two solutions $r^n = e^{\pm i n\theta}$ gives

$$x^n = A\cos(n\theta + \varphi),$$

where $A$ and $\varphi$ are set by the initial conditions. The numerical phase therefore grows by $\theta$ at each step.

The exact solution is $x(t) = A\cos(t + \varphi)$. At the discrete times $t^n = n\Delta t$:

$$x(t^n) = A\cos(n\Delta t + \varphi),$$

so the exact phase grows by $\Delta t$ at each step. Both solutions have the same amplitude (the roots have modulus 1); they only differ by their phase increment, $\theta$ instead of $\Delta t$.

To compare $\theta$ with $\Delta t$, expand $\cos\Delta t = 1 - \frac{\Delta t^2}{2} + \frac{\Delta t^4}{24} - \dots$ and write $\theta = \Delta t + \varepsilon$. To first order in $\varepsilon$,

$$\cos\theta \approx \cos\Delta t - \varepsilon\sin\Delta t \approx 1 - \frac{\Delta t^2}{2} + \frac{\Delta t^4}{24} - \varepsilon\,\Delta t.$$

Identifying with $\cos\theta = 1 - \Delta t^2/2$ gives

$$\varepsilon = \theta - \Delta t \approx \frac{\Delta t^3}{24} > 0.$$

The numerical solution turns slightly faster than the exact one. After $n = t/\Delta t$ steps, the phase error is

$$n\,\varepsilon \approx \frac{t\,\Delta t^2}{24},$$

which grows linearly in time and is second order in $\Delta t$. 


### Stable does not mean accurate.

At $\Delta t\,\omega_p = 1.99$ the scheme is stable, yet the energy reaches about 50 times its exact value (Figure 2). Physical results require $\omega_p \Delta t \ll 2$.


### Prescribed fields only. 

These tests do not involve the self-consistent field, which will be validated separately.