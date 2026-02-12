
# Admission

1) Написать программу на MPI параллельного вычисления числа пи 
2) Написать рограмму, которая замеряет время коммуникации между двумя узлами
3) [lab1](lab1.pdf)

# Run

```shell
mpicc file.c -o a.out && mpirun -np <proc amount> ./a.out
```