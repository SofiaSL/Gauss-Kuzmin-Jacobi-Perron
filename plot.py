# -*- coding: utf-8 -*-
import matplotlib.pyplot as plt
import numpy as np
import os
#import random
from math import log

N = 50

#H = np.fromfile('C:/Users/55119/projects/Jacobi-Perron/arrayp', dtype='int')
#H = np.fromfile(os.path.join(os.path.dirname(__file__), "outnew.txt"), dtype='int')
#H = H.reshape(400,400)
import csv

data = []
with open(os.path.join(os.path.dirname(__file__), "out2.txt"), 'r', newline='') as file:
    csv_reader = csv.reader(file)
    for row in csv_reader:
        data.append(row)
data[0].pop()
H = np.array([int(x) for x in data[0]])
#H = np.array(data[0])
H = H.reshape(N,N)

X = np.arange(0, 1, 1.0/N)
Y = np.arange(0, 1, 1.0/N)
X, Y = np.meshgrid(X, Y)

Z = np.zeros((N,N))
for i in range(N):
    for j in range(N):
        x = i / N
        y = j / N
        Z[i][j] = log(1.0+H[i][j]) * (1+x)**0.5
        
        #if j >= 200:
        #    Z[i][j] = H[i][j]
        #else:
        #    Z[i][j] = H[i][j]
#Z = Z.T

plt.figure(figsize=(20, 20), dpi=80)
ax = plt.axes(projection='3d')
ax.view_init(10,60)
ax.plot_surface(X, Y, Z)

#np.savetxt(os.path.join(os.path.dirname(__file__), "numpy.txt"), H,fmt='%s')

'''Gauss = []
for i in range(N):
    Gauss.append(-log(1.0+i/N))
    
plt.plot(np.diagonal(Z))
plt.plot(Gauss)'''