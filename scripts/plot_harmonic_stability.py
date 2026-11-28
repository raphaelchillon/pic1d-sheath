"""Leapfrog on the harmonic test: stability limit of the time step.

Reads output/harmonic_dt1.99.txt and output/harmonic_dt2.1.txt, written by
tests/test_pusher_harmonic.c with dt set by hand, and plots the energy of
particle 2 (x0 = 1, v0 = 1) over the whole run, one time step per panel.
"""
import numpy as np
import matplotlib.pyplot as plt

# One panel per run: (time step, label shown in the panel title).
runs = [("1.99", "stable"), ("2.1", "unstable")]

fig, axes = plt.subplots(len(runs), 1, sharex=True, figsize=(8, 6))

for ax, (dt, status) in zip(axes, runs):
    # Particle 2: time is column 0, W is column 7, exact W is column 8.
    t, W, W_th = np.loadtxt(f"output/harmonic_dt{dt}.txt",
                            usecols=(0, 7, 8), unpack=True)

    ax.plot(t, W_th, "-", label="exact solution")
    ax.plot(t, W, "--", label="leapfrog")

    ax.set_yscale("log")
    ax.set_ylabel(r"$W/(k_B T_e)$")
    ax.set_title(rf"$\Delta t\,\omega_p = {dt}$ ({status})")

axes[-1].set_xlabel(r"$t\,\omega_p$")

handles, labels = axes[0].get_legend_handles_labels()
fig.legend(handles, labels, loc="upper center", ncol=2)
fig.tight_layout(rect=(0, 0, 1, 0.94))

fig.savefig("output/stability.png", dpi=150)
print("Saved in output/stability.png")