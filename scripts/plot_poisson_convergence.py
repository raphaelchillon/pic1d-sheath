"""Plots of the poisson convergence"""
import numpy as np
import matplotlib.pyplot as plt

x, err_phi, err_E = np.loadtxt("output/poisson_convergence.txt", unpack=True)

fig, (ax1, ax2) = plt.subplots(2, 1, sharex=True, figsize=(7, 6))

ref_phi = err_phi[0] * (x / x[0])**2
ref_E   = err_E[0]   * (x / x[0])**2

ax1.loglog(x, err_phi, "o",label="numerical error")
ax1.loglog(x, ref_phi, "--", label="slope 2")
ax1.set_ylabel(r"Error on $\phi$")
ax1.grid(True, which="both")
ax1.legend()

ax2.loglog(x, err_E, "o", label="numerical error")
ax2.loglog(x, ref_E, "--", label="slope 2")
ax2.set_xlabel(r"$\Delta x/\lambda_D$")
ax2.set_ylabel("Error on E")
ax2.grid(True, which="both")
ax2.set_xticks(x)
ax2.set_xticklabels([f"{v:g}" for v in x])
ax2.legend()

fig.tight_layout()
fig.savefig("output/poisson_convergence.png", dpi=150)
print("Saved in output/poisson_convergence.png")