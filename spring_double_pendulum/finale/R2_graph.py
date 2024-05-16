import numpy as np
import matplotlib.pyplot as plt
from statistics import mean

# Carica i dati come prima
x = []
y = []
for line in open('R2.txt', 'r'):
    lines = [i for i in line.split()]
    x.append(lines[0])
    y.append(float(lines[1]))

average = mean(y)

# Genera una lista di valori da 0 al punteggio massimo, con passi di 10
#y_ticks = np.arange(0, len(y)+1, len(y)/5)
x_ticks = np.arange(0, len(x)+1, len(x)/2)

plt.title("<R^2> for spring multipendulum")
plt.xlabel('Time')
plt.ylabel('<R^2>')

# Usa solo le etichette definite in y_ticks sull'asse y
#plt.yticks(y_ticks)
plt.xticks(x_ticks)

plt.plot(x, y,  c='g')
plt.axhline(y = average, color = 'r', linestyle = '-') 

print(average)

plt.show()
