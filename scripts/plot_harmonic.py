"""Leapfrog on the harmonic test: phase error but bounded energy.

Reads output/harmonic.txt, written by tests/test_pusher_harmonic.c,
and plots particle 2 (x0 = 1, v0 = 1) at early and late times.
"""
import numpy as np
import matplotlib.pyplot as plt

# Particle 2 is in columns 5 to 8 of output/harmonic.txt (see its header).
t, x, x_th, W, W_th = np.loadtxt("output/harmonic.txt",
                                 usecols=(0, 5, 6, 7, 8), unpack=True)

# 2 rows (x, then W) x 2 columns (early times, late times).
# sharex="col": both panels of a column share the same time axis.
# sharey="row": both panels of a row share the same vertical scale.
fig, axes = plt.subplots(2, 2, sharex="col", sharey="row", figsize=(10, 6))

windows = [(0, 30), (600, 628)]
titles = ["First periods", "Last periods"]

for col in range(2):
    ax_x = axes[0, col]  # top row: position
    ax_W = axes[1, col]  # bottom row: energy

    ax_x.plot(t, x_th, "-", label="exact solution")
    ax_x.plot(t, x, "--", label="leapfrog")
    ax_W.plot(t, W_th, "-")
    ax_W.plot(t, W, "--")

    ax_x.set_xlim(windows[col])
    ax_x.set_title(titles[col])
    ax_W.set_xlabel(r"$t\,\omega_p$")
    ax_W.ticklabel_format(axis="y", useOffset=False)

axes[0, 0].set_ylabel(r"$x/\lambda_D$")
axes[1, 0].set_ylabel(r"$W/(k_B T_e)$")

handles, labels = axes[0, 0].get_legend_handles_labels()
fig.legend(handles, labels, loc="upper center", ncol=2)
fig.tight_layout(rect=(0, 0, 1, 0.94))

fig.savefig("output/harmonic.png", dpi=150)
print("Saved in output/harmonic.png")