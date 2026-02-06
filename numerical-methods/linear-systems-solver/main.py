#Michał Mrowicki, 197982, gr.1
# Implementacja i analiza metod rozwiązujących układy równań liniowych:
# Metody iteracyjne: Jacobiego, Gaussa-Seidela
# Metoda bezpośrednia: LU
# Parametry wyliczone na podstawie mojegu numeru indeksu:
# N=1282, c=8, d=2, e=9, f=7

import numpy as np
import matplotlib.pyplot as plt
import time

N=1282
e=9
f=7

a1=5+e      # 14, główna diagonlna
a2=a3=-1    # poddiagonalne

# ===== ZADANIE A =====
#wektor b
n = np.arange(1,N+1)
b = np.sin(n * (f+1))   # f + 1 = 8

#macierz A (5-diagonalna)
A = np.zeros((N,N))
np.fill_diagonal(A,a1)      #główna diagonalna = a1 = 14

np.fill_diagonal(A[1:],a2)      #pierwsza dolna poddiagonalna = a2 = -1
np.fill_diagonal(A[:,1:],a2)    #pierwsza górna poddiagonalna = a2 = -1

np.fill_diagonal(A[2:],a3)      #druga dolna diagonalna = a2 = -1
np.fill_diagonal(A[:,2:],a3)    #druga górna diagonalna = a2 = -1

# ===== ZADANIE B =====
def jacobi(A, b, tol=1e-9, max_iter=1000):
    N=len(b)
    x=np.zeros(N)   #początkowe przybliżenie
    residuum_norms=[]   #lista do przechowywania normy resuduum

    for k in range(max_iter):
        x_new = np.copy(x)
        for i in range(N):
            sum_ = np.dot(A[i,:],x) - A[i,i] * x[i]
            x_new[i] = (b[i] - sum_) / A[i,i]

        residuum = np.linalg.norm(np.dot(A,x_new) - b)
        residuum_norms.append(residuum)

        if residuum < tol:
            break

        x = np.copy(x_new)

    return residuum_norms


def gauss_seidel(A, b, tol=1e-9, max_iter=1000):
    N = len(b)
    x = np.zeros(N)
    residuum_norms = []

    for k in range(max_iter):
        for i in range(N):
            sum_ = np.dot(A[i,:i], x[:i]) + np.dot(A[i, i+1:], x[i+1:])
            x[i] = (b[i] - sum_) / A[i,i]

        residuum = np.linalg.norm(np.dot(A,x) - b)
        residuum_norms.append(residuum)

        if residuum < tol:
            break

    return residuum_norms

start_time = time.time()
residuum_jacobi = jacobi(A, b)
end_time = time.time()
print("ZADANIE B:")
print("# Jacobi #")
print(f"Jacobi Time: {end_time - start_time:.4f} sec")
if len(residuum_jacobi) == 1000:
    print("Uwaga: Meteod Jacobiego przy 1000 iteracjach nie osiągnęła wymaganej dokładności.\n")
else:
    print(f"Liczba iteracji metody Jacobiego: {len(residuum_jacobi)}\n")

start_time = time.time()
residuum_gauss_seidel = gauss_seidel(A, b)
end_time = time.time()
print("# Gauss Seidel #")
print(f"Gauss-Seidel Time: {end_time - start_time:.4f} sec")
if len(residuum_gauss_seidel) == 1000:
    print("Uwaga: Meteod Gaussa-Seidela przy 1000 iteracjach nie osiągnęła wymaganej dokładności.\n")
else:
    print(f"Liczba iteracji metody Gaussa-Seidela: {len(residuum_gauss_seidel)}\n")

#wykres
plt.figure(figsize=(10, 6))
plt.plot(residuum_jacobi, label='Jacobi', color='blue')
plt.plot(residuum_gauss_seidel, label='Gauss-Seidel', color='red')
plt.yscale('log')
plt.xlabel('Iteracje')
plt.ylabel('Norma residuum (skala logarytmiczna)')
plt.legend()
plt.title('Zmiana normy residuum w kolejnych iteracjach')
plt.grid(True, which='both', ls='--')
plt.show()

# ===== ZADANIE C =====
A_new = np.copy(A)
np.fill_diagonal(A_new, 3)      #główna diagonalna macierzy A_new: a1 = 3

#Macierz A    : a1=14, a2=a3=-1
#Macierz A_new: a1=3 , a2=a3=-1

start_time = time.time()
residuum_jacobi = jacobi(A_new, b)
end_time = time.time()
print("ZADANIE C:")
print("# Jacobi #")
print(f"Jacobi Time: {end_time - start_time:.4f} sec")
if len(residuum_jacobi) == 1000:
    print("Uwaga: Meteod Jacobiego przy 1000 iteracjach nie osiągnęła wymaganej dokładności.\n")
else:
    print(f"Liczba iteracji metody Jacobiego: {len(residuum_jacobi)}\n")

start_time = time.time()
residuum_gauss_seidel = gauss_seidel(A_new, b)
end_time = time.time()
print("# Gauss Seidel #")
print(f"Gauss-Seidel Time: {end_time - start_time:.4f} sec")
if len(residuum_gauss_seidel) == 1000:
    print("Uwaga: Meteod Gaussa-Seidela przy 1000 iteracjach nie osiągnęła wymaganej dokładności.\n")
else:
    print(f"Liczba iteracji metody Gaussa-Seidela: {len(residuum_gauss_seidel)}\n")

#wykres
plt.figure(figsize=(10, 6))
plt.plot(residuum_jacobi, label='Jacobi', color='blue')
plt.plot(residuum_gauss_seidel, label='Gauss-Seidel', color='red')
plt.yscale('log')
plt.xlabel('Iteracje')
plt.ylabel('Norma residuum (skala logarytmiczna)')
plt.legend()
plt.title('Zmiana normy residuum w kolejnych iteracjach')
plt.grid(True, which='both', ls='--')
plt.show()


# ===== ZADANIE D =====
def lu(A):
    N = A.shape[0]
    L = np.zeros((N, N))
    U = np.zeros((N, N))

    for i in range(N):
        # Górna macierz trójkątna U
        U[i, i:] = A[i, i:] - np.dot(L[i, :i], U[:i, i:])

        # Dolna macierz trójkątna L
        L[i, i] = 1
        L[i + 1:, i] = (A[i + 1:, i] - np.dot(L[i + 1:, :i], U[:i, i])) / U[i, i]

    if np.any(np.diag(U) == 0):
        print("Uwaga: Zera na przekątnej U - możliwa niestabilność lub dzielenie przez 0.")

    return L, U

def forward_substitution(L, b):
    N = L.shape[0]
    y = np.zeros(N)
    for i in range(N):
        y[i] = b[i] - np.dot(L[i, :i], y[:i])
    return y

def backward_substitution(U, y):
    N = U.shape[0]
    x = np.zeros(N)
    for i in reversed(range(N)):
        x[i] = (y[i] - np.dot(U[i, i + 1:], x[i + 1:])) / U[i, i]
    return x

#rozwiązywanie układu równań metodą LU
start_time = time.time()
L, U = lu(A_new)
y = forward_substitution(L, b)
x = backward_substitution(U, y)
end_time = time.time()

residuum = np.linalg.norm(np.dot(A_new, x) - b)
print("ZADANIE D:")
print(f"Norma residuum: {residuum:.5e}")
print(f"Czas wykonania: {end_time - start_time:.5f} sec\n")


# ===== ZADANIE E =====

Ns = [100, 500, 1000, 2000, 3000]
times_jacobi = []
times_gauss_seidel = []
times_lu = []
i = 0

print("ZADANIE E:")

for N in Ns:
    print(f"Test dla N={N}")
    A = np.zeros((N, N))
    np.fill_diagonal(A, 14)
    np.fill_diagonal(A[1:], -1)
    np.fill_diagonal(A[:, 1:], -1)
    np.fill_diagonal(A[2:], -1)
    np.fill_diagonal(A[:, 2:], -1)

    n = np.arange(1, N + 1)
    b = np.sin(n * 8)  # f+1 = 8

    print(A)
    #Jacobi
    start_time = time.time()
    _ = jacobi(A,b)
    end_time = time.time()
    times_jacobi.append(end_time - start_time)

    #Gauss-Seidel
    start_time = time.time()
    _ = gauss_seidel(A, b)
    end_time = time.time()
    times_gauss_seidel.append(end_time - start_time)

    #LU
    start_time = time.time()
    L,U = lu(A)
    y = forward_substitution(L, b)
    x = backward_substitution(U, y)
    end_time = time.time()
    times_lu.append(end_time - start_time)

    print(f"Jacobi      : {times_jacobi[i]:.5f} sec.")
    print(f"Gauss-Seidel: {times_gauss_seidel[i]:.5f} sec.")
    print(f"LU          : {times_lu[i]:.5f} sec.\n")
    i+=1

#Wykres 1 - skala liniowa
plt.figure(figsize=(10, 6))
plt.plot(Ns, times_jacobi, label='Jacobi', marker='o')
plt.plot(Ns, times_gauss_seidel, label='Gauss-Seidel', marker='o')
plt.plot(Ns, times_lu, label='LU', marker='o')
plt.xlabel('Liczba niewiadomych (N)')
plt.ylabel('Czas [s]')
plt.title('Czas rozwiązywania układu równań w zależności od N (skala liniowa)')
plt.legend()
plt.grid(True, which='both', ls='--')
plt.tight_layout()
plt.show()

#Wykres 2 - skala log
plt.figure(figsize=(10, 6))
plt.plot(Ns, times_jacobi, label='Jacobi', marker='o')
plt.plot(Ns, times_gauss_seidel, label='Gauss-Seidel', marker='o')
plt.plot(Ns, times_lu, label='LU', marker='o')
plt.xlabel('Liczba niewiadomych (N)')
plt.ylabel('Czas [s] (skala logarytmiczna)')
plt.yscale('log')
plt.title('Czas rozwiązywania układu równań w zależności od N (skala logarytmiczna)')
plt.legend()
plt.grid(True, which="both", ls="--")
plt.tight_layout()
plt.show()
