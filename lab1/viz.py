import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D

# Загрузка данных из CSV
file_path = 'data/u.csv'
data = pd.read_csv(file_path, delimiter=';')

# Извлечение значений t, x и u
t = data['t']
x = data['x']
u = data['u']

# Создание meshgrid для графика
T, X = np.meshgrid(t.unique(), x.unique())
U = np.zeros(T.shape)

# Заполнение массива U соответствующими значениями u из данных
for i, t_val in enumerate(t.unique()):
    for j, x_val in enumerate(x.unique()):
        U[j, i] = data[(data['t'] == t_val) & (data['x'] == x_val)]['u'].values[0]

# Создание 3D графика
fig = plt.figure(figsize=(10, 6))
ax = fig.add_subplot(111, projection='3d')
ax.plot_surface(T, X, U, cmap='viridis')

# Подписи и заголовок
ax.set_xlabel('Time (t)')
ax.set_ylabel('Position (x)')
ax.set_zlabel('U(t, x)')
ax.set_title('3D Plot of U(t, x)')

plt.show()
