import csv
import numpy as np
import matplotlib.pyplot as plt

#wczytywanie danych z pliku csv, zwraca tablice x i y jako floaty
def load_data(filepath):
    x, y = [], []
    with open(filepath, newline='') as csvfile:
        reader = csv.reader(csvfile)
        next(reader)  #pomiń nagłówek pliku csv
        for row in reader:
            xi, yi = row[0], row[1]
            x.append(float(xi))
            y.append(float(yi))
    return np.array(x), np.array(y)

#węzły czebyszewa dla przedziału x_range, n to liczba węzłów
def chebyshev_nodes(x_range, n):
    a, b = x_range[0], x_range[-1]
    #obliczanie pozycji węzłów czebyszewa za pomocą wzoru kosinusowego
    return np.array([
        0.5 * (a + b) + 0.5 * (b - a) * np.cos((2 * k + 1) * np.pi / (2 * n))
        for k in range(n)
    ])

#zwraca y dla zadanych x_nodes, interpolując liniowo po danych x_all i y_all
def get_y_from_x(x_all, y_all, x_nodes):
    return np.interp(x_nodes, x_all, y_all)

#interpolacja lagrange'a: dla zadanych węzłów (x_nodes,y_nodes) oblicza wartości w punktach x_values
def lagrange_interpolation(x_nodes, y_nodes, x_values):
    def L(k, x):
        #podstawowa funkcja bazowa lagrange'a L_k(x)
        result = 1
        for i, xi in enumerate(x_nodes):
            if i != k:
                result *= (x - xi) / (x_nodes[k] - xi)
        return result

    y_interp = []
    for x in x_values:
        #sumujemy iloczyny y_nodes[k]*L(k,x) dla wszystkich k
        y = sum(y_nodes[k] * L(k, x) for k in range(len(x_nodes)))
        y_interp.append(y)
    return np.array(y_interp)

#naturalny splajn kubiczny, interpoluje funkcję pomiędzy węzłami (x_nodes,y_nodes)
def cubic_spline(x_nodes, y_nodes, x_values):
    n = len(x_nodes) - 1
    h = [x_nodes[i + 1] - x_nodes[i] for i in range(n)]  #odległości między węzłami
    alpha = [0] + [
        #obliczanie wartości alpha potrzebnych do układu równań dla drugich pochodnych
        3 / h[i] * (y_nodes[i + 1] - y_nodes[i]) - 3 / h[i - 1] * (y_nodes[i] - y_nodes[i - 1])
        for i in range(1, n)
    ]

    l = [1] + [0] * n  #wektor l w rozwiązywaniu układu trójdiagonalnego
    mu = [0] * n       #wektor mu
    z = [0] * (n + 1)  #wektor z

    #rozwiązywanie układu równań trójdiagonalnych metodą eliminacji do obliczenia drugich pochodnych
    for i in range(1, n):
        l[i] = 2 * (x_nodes[i + 1] - x_nodes[i - 1]) - h[i - 1] * mu[i - 1]
        mu[i] = h[i] / l[i]
        z[i] = (alpha[i] - h[i - 1] * z[i - 1]) / l[i]

    l[n] = 1
    z[n] = 0

    c = [0] * (n + 1)  #współczynniki c drugich pochodnych
    b = [0] * n        #współczynniki b pierwszych pochodnych
    d = [0] * n        #współczynniki d trzecich pochodnych

    #obliczanie współczynników c,b,d wstecznie
    for j in reversed(range(n)):
        c[j] = z[j] - mu[j] * c[j + 1]
        b[j] = (y_nodes[j + 1] - y_nodes[j]) / h[j] - h[j] * (c[j + 1] + 2 * c[j]) / 3
        d[j] = (c[j + 1] - c[j]) / (3 * h[j])

    y_interp = []
    #dla każdego x z x_values znajdujemy przedział i interpolujemy wartość splajnem
    for x in x_values:
        found = False
        for i in range(n):
            if x_nodes[i] <= x <= x_nodes[i + 1]:
                dx = x - x_nodes[i]
                #wzór splajnu kubicznego: s(x) = y_i + b_i*dx + c_i*dx^2 + d_i*dx^3
                s = y_nodes[i] + b[i] * dx + c[i] * dx ** 2 + d[i] * dx ** 3
                y_interp.append(s)
                found = True
                break
        if not found:
            #ekstrapolacja na końcach danych (poza zakresem węzłów)
            if x < x_nodes[0]:
                dx = x - x_nodes[0]
                s = y_nodes[0] + b[0] * dx + c[0] * dx ** 2 + d[0] * dx ** 3
            else:
                dx = x - x_nodes[-2]
                s = y_nodes[-2] + b[-1] * dx + c[-1] * dx ** 2 + d[-1] * dx ** 3
            y_interp.append(s)

    return np.array(y_interp)

#wizualizacja oryginalnych danych, węzłów i interpolacji
def plot_interpolation(x_all, y_all, x_nodes, y_nodes, y_interp, method_name, num_nodes, title_prefix):
    plt.figure(figsize=(10, 5))
    plt.plot(x_all, y_all, label="oryginalne dane", color='gray', linewidth=1)
    plt.scatter(x_nodes, y_nodes, label="węzły interpolacji", color='red')
    plt.plot(x_all, y_interp, label=f"interpolacja ({method_name})", color='blue')
    plt.title(f"{title_prefix}: {method_name} — {num_nodes} węzłów")
    plt.xlabel("dystans (m)")
    plt.ylabel("wysokość (m)")
    plt.legend()
    plt.grid(True)
    plt.show()

def plot_original_data(x, y, title):
    plt.figure(figsize=(10, 5))
    plt.plot(x, y, label="oryginalne dane", color='black', linewidth=1.5)
    plt.title(f"{title} – profil wysokości terenu")
    plt.xlabel("dystans (m)")
    plt.ylabel("wysokość (m)")
    plt.grid(True)
    plt.legend()
    plt.show()

#przeprowadza analizę interpolacji dla różnych metod i typów węzłów
def run_analysis(x_all, y_all, method='lagrange', node_type='equally', title_prefix=''):
    for num_nodes in [5, 10, 20, 40, 80]:
        if node_type == 'chebyshev':
            #generowanie węzłów czebyszewa i interpolacja y w tych punktach
            x_nodes = chebyshev_nodes(x_all, num_nodes)
            y_nodes = get_y_from_x(x_all, y_all, x_nodes)
            node_label = "chebysheva"
        else:
            #wybieranie węzłów równomiernych po indeksach
            indices = np.linspace(0, len(x_all) - 1, num_nodes, dtype=int)
            x_nodes = x_all[indices]
            y_nodes = y_all[indices]
            node_label = "równomierne"

        if method == 'lagrange':
            y_interp = lagrange_interpolation(x_nodes, y_nodes, x_all)
            method_name = "lagrange"
        else:
            y_interp = cubic_spline(x_nodes, y_nodes, x_all)
            method_name = "spline cubic"

        plot_interpolation(x_all, y_all, x_nodes, y_nodes, y_interp, method_name + f" ({node_label})", num_nodes, title_prefix)


#MAIN
files = {
    "Mount Everest": "MountEverest.csv",
    "Spacerniak Gdańsk": "SpacerniakGdansk.csv"
}

for name, filename in files.items():
    x_all, y_all = load_data(filename)

    # wykres oryginalnych danych terenu
    plot_original_data(x_all, y_all, title=name)

    #lagrange - węzły równomierne
    run_analysis(x_all, y_all, method='lagrange', node_type='equally', title_prefix=name)

    #lagrange - węzły czebyszewa
    run_analysis(x_all, y_all, method='lagrange', node_type='chebyshev', title_prefix=name)

    #splajn - węzły równomierne
    run_analysis(x_all, y_all, method='spline', node_type='equally', title_prefix=name)

    #splajn - węzły czebyszewa
    #run_analysis(x_all, y_all, method='spline', node_type='chebyshev', title_prefix=name)
