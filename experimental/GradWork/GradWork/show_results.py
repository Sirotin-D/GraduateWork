from mpl_toolkits.mplot3d import Axes3D
from matplotlib import cm
import matplotlib.pyplot as plt
import numpy as np

x = []
y = []
z = []

asd = "n=20 m = 20"

for line in open('out.txt', 'r'):
    values = [float(s) for s in line.split()]
    x.append(values[0])
    y.append(values[1])
    z.append(values[2])

plt.figure()
ax = plt.axes(projection='3d')
ax.plot3D(x, y, z, 'red')
plt.show()
