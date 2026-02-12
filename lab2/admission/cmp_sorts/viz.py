import matplotlib.pyplot as plt


qsort_times = [0.02214, 0.125385, 0.26601]
par_sort_times = [0.00483811, 0.0238802, 0.0523134]
for i in range(len(qsort_times)):
    qsort_times[i] *= 1000
    par_sort_times[i] *= 1000

sizes = [100000, 500000, 1000000]

for i in range(len(sizes)):
    sizes[i] /= 4000



# Строим график
plt.figure(figsize=(10, 6))
plt.plot(sizes, qsort_times, label="qsort", marker='o')
plt.plot(sizes, par_sort_times, label="par_sort", marker='x')
plt.xlabel('arr size (Kb)')
plt.ylabel('exec time (ms)')
plt.title('Sorters comparison')
plt.legend()
plt.grid(True)
plt.show()