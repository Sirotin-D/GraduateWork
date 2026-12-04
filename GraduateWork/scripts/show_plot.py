import argparse

import matplotlib.pyplot as plt
from matplotlib import cm

parser = argparse.ArgumentParser(
    description="Draw the numerical solution surface written by the application.")
parser.add_argument("data_file", help="text file with three columns: x, y and value")
parser.add_argument("--title", default="", help="title to place above the plot")
args = parser.parse_args()

x = []
y = []
z = []

with open(args.data_file, 'r') as source:
    for line in source:
        values = [float(s) for s in line.split()]
        x.append(values[0])
        y.append(values[1])
        z.append(values[2])

fig = plt.figure()
ax = fig.add_subplot(projection='3d')
ax.plot_trisurf(x, y, z, cmap=cm.jet, linewidth=0.2)
plt.title(args.title)
plt.xlabel("x")
plt.ylabel("y")
plt.show()
