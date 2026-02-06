import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# ===== ===== ZADANIE 2 ===== =====
# Wczytanie danych z pliku
df = pd.read_csv("wig20.csv", parse_dates=["Data"], index_col="Data")

# WYKRES1 Ceny zakmnięcia
plt.figure(figsize=(10, 5))
plt.plot(df.index, df["Zamkniecie"].values, label='Cena zamknięcia', color='green', linewidth=1.0)
plt.legend()
plt.title("Wykres 1: Cena zamknięcia dla WIG20")
plt.xlabel("Data")
plt.ylabel("Cena")
plt.grid()
plt.show()



# ===== ===== ZADANIE 3 ===== =====
# Obliczenie EMA
def ema_numpy(values, period):
    a = 2/(period+1)
    ema = np.zeros_like(values)
    ema[0] = values[0]

    for i in range(1, len(values)):
        ema[i] = a * values[i] + (1-a) * ema[i-1]

    return ema

# Obliczanie MACD
df["EMA_12"] = ema_numpy(df["Zamkniecie"].values, 12)   #Obliczenie EMA dla okresów 12 dni
df["EMA_26"] = ema_numpy(df["Zamkniecie"].values, 26)   #Obliczenie EMA dla okresów 24 dni
df["MACD"] = df["EMA_12"] - df["EMA_26"]                       #Obliczenie MACD
df["Signal_Line"] = ema_numpy(df["MACD"].values, 9)     #Obliczenie linii sygnałowej (EMA 9 dni MACD)

# Przecięcia MACD i Signal:
df["MACD_Signal_Diff"] = df["MACD"] - df["Signal_Line"]
df["Crossover"] = np.where((df["MACD_Signal_Diff"].shift(1) < 0) & (df["MACD_Signal_Diff"] > 0), "BUY",
                    np.where((df["MACD_Signal_Diff"].shift(1) > 0) & (df["MACD_Signal_Diff"] < 0), "SELL", None))

# WYKRES2 MACD i Signal
plt.figure(figsize=(10, 5))
plt.plot(df.index, df["MACD"], label="MACD", color="blue")
plt.plot(df.index, df["Signal_Line"], label="Signal Line", color="orange", linestyle="--")
plt.legend()
plt.title("Wykres 2: Wskaźnik MACD i linia sygnałowa")
plt.xlabel("Data")
plt.ylabel("Wartość")
plt.grid()
plt.show()


# WYKRES3 Oznaczone przecięcia dla MACD
#Przecięcia
buy_signals = df[df["Crossover"] == "BUY"]
sell_signals = df[df["Crossover"] == "SELL"]

plt.figure(figsize=(10, 5))
plt.plot(df.index, df["MACD"], label="MACD", color="blue")
plt.plot(df.index, df["Signal_Line"], label="Signal Line", color="orange", linestyle="--")
plt.scatter(buy_signals.index, buy_signals["MACD"], marker="^", color="green", label="Buy Signal")
plt.scatter(sell_signals.index, sell_signals["MACD"], marker="v", color="red", label="Sell Signal")
plt.legend()
plt.title("Wykres 3: Sygnały kupna i sprzedaży dla wskaźnika MACD")
plt.xlabel("Data")
plt.ylabel("Wartość")
plt.grid()
plt.show()

# WYKRES4 Przecięica na wykresie Zakmnięć dla WIG20
plt.figure(figsize=(10, 5))
plt.plot(df.index, df["Zamkniecie"].values, label='Cena zamknięcia', color='blue', linewidth=1.0)
plt.scatter(buy_signals.index, buy_signals["Zamkniecie"], marker="^", color="green", label="Buy Signal")
plt.scatter(sell_signals.index, sell_signals["Zamkniecie"], marker="v", color="red", label="Sell Signal")
plt.legend()
plt.title("Wykres 4: Cena zamknięcia z oznaczonymi przecięciami dla WIG20")
plt.xlabel("Data")
plt.ylabel("Cena")
plt.grid()
plt.show()



# ===== ===== ZADANIE 4 ===== =====
# 4. Przedziały czasowe
start_date_1 = "2013-01-06"
end_date_1 = "2014-01-05"

# Filtracja danych dla przedziału I
df_1 = df[(df.index >= start_date_1) & (df.index <= end_date_1)]

# WYKRES5 Cena zamknięcia dla przedziału I (2013-01-06 - 2014-01-05)
plt.figure(figsize=(10, 5))
plt.plot(df_1.index, df_1["Zamkniecie"], label="Cena zamknięcia", color="blue")

buy_signals_1 = df_1[df_1["Crossover"] == "BUY"]
sell_signals_1 = df_1[df_1["Crossover"] == "SELL"]
plt.scatter(buy_signals_1.index, buy_signals_1["Zamkniecie"], marker="^", color="green", label="Buy Signal")
plt.scatter(sell_signals_1.index, sell_signals_1["Zamkniecie"], marker="v", color="red", label="Sell Signal")

plt.legend()
plt.title("Wykres 5: Cena zamknięcia i sygnały kupna/sprzedaży między 06.01.2013 a 05.01.2014")
plt.xlabel("Data")
plt.ylabel("Cena")
plt.grid()
plt.show()


# WYKRES6 MACD i Signal dla przedziału I (2013-01-06 - 2014-01-05)
plt.figure(figsize=(10, 5))
plt.plot(df_1.index, df_1["MACD"], label="MACD", color="blue")
plt.plot(df_1.index, df_1["Signal_Line"], label="Signal Line", color="orange", linestyle="--")
plt.scatter(buy_signals_1.index, buy_signals_1["MACD"], marker="^", color="green", label="Buy Signal")
plt.scatter(sell_signals_1.index, sell_signals_1["MACD"], marker="v", color="red", label="Sell Signal")

plt.legend()
plt.title("Wykres 6: MACD, Signal Line i sygnały kupna/sprzedaży między 06.01.2013 a 05.01.2014")
plt.xlabel("Data")
plt.ylabel("Wartość")
plt.grid()
plt.show()


start_date_2 = "2022-01-02"
end_date_2 = "2024-01-07"

# Filtracja danych dla przedziału II
df_2 = df[(df.index >= start_date_2) & (df.index <= end_date_2)]

# WYKRES7 Cena zamknięcia dla przedziału II (2022-01-02 - 2024-01-07)
plt.figure(figsize=(10, 5))
plt.plot(df_2.index, df_2["Zamkniecie"], label="Cena zamknięcia", color="blue")

buy_signals_2 = df_2[df_2["Crossover"] == "BUY"]
sell_signals_2 = df_2[df_2["Crossover"] == "SELL"]
plt.scatter(buy_signals_2.index, buy_signals_2["Zamkniecie"], marker="^", color="green", label="Buy Signal")
plt.scatter(sell_signals_2.index, sell_signals_2["Zamkniecie"], marker="v", color="red", label="Sell Signal")

plt.legend()
plt.title("Wykres 7: Cena zamknięcia i sygnały kupna/sprzedaży między 02.01.2022 a 07.01.2024")
plt.xlabel("Data")
plt.ylabel("Cena")
plt.grid()
plt.show()


# WYKRES8 MACD i Signal dla przedziału II (2022-01-02 - 2024-01-07)
plt.figure(figsize=(10, 5))
plt.plot(df_2.index, df_2["MACD"], label="MACD", color="blue")
plt.plot(df_2.index, df_2["Signal_Line"], label="Signal Line", color="orange", linestyle="--")
plt.scatter(buy_signals_2.index, buy_signals_2["MACD"], marker="^", color="green", label="Buy Signal")
plt.scatter(sell_signals_2.index, sell_signals_2["MACD"], marker="v", color="red", label="Sell Signal")

plt.legend()
plt.title("Wykres 8: MACD, Signal Line i sygnały kupna/sprzedaży między 02.01.2022 a 07.01.2024")
plt.xlabel("Data")
plt.ylabel("Wartość")
plt.grid()
plt.show()


# ===== ===== ZADANIE 5 ===== =====
df_filtered = df.dropna(subset=["MACD", "Signal_Line", "Crossover"])

initial_cash = 1000
cash = initial_cash
shares = 0
portfolio_values = []
transactions = []


for date, row in df_filtered.iterrows():
    price = row["Zamkniecie"]

    if row["Crossover"] == "BUY" and cash > 0:
        shares = cash / price
        cash = 0
        transactions.append((date, "BUY", price))
        position = "BUY"

    elif row["Crossover"] == "SELL" and shares > 0:
        cash = shares * price
        shares = 0
        transactions.append((date, "SELL", price))

    portfolio_values.append((date, cash + shares * price))

portfolio_df = pd.DataFrame(portfolio_values, columns=["Date", "Portfolio_Value"]).set_index("Date")

profits = sum(1 for i in range(1, len(transactions), 2) if transactions[i][2] > transactions[i - 1][2])
losses = sum(1 for i in range(1, len(transactions), 2) if transactions[i][2] < transactions[i - 1][2])
total_trades = profits + losses
success_rate = profits / total_trades if total_trades > 0 else 0

# Wyniki końcowe
final_value = cash + shares * df_filtered.iloc[-1]["Zamkniecie"]
print(f"Początkowa wartość portfela: {initial_cash}")
print(f"Końcowa wartość portfela: {final_value:.2f}")
print(f"Bilans {final_value - initial_cash:.2f}")
print(f"Liczba transakcji: {total_trades},\nZyskowne: {profits},\nStratne: {losses},\nSkuteczność: {success_rate:.2%}")

# WYKRES9: Symulacja portfela
plt.figure(figsize=(10, 5))
plt.plot(portfolio_df.index, portfolio_df["Portfolio_Value"], label="Wartość portfela", color="black")

dates_buy = [date for date, action, price in transactions if action == "BUY"]
values_buy = [portfolio_df.loc[date, "Portfolio_Value"] for date in dates_buy]
dates_sell = [date for date, action, price in transactions if action == "SELL"]
values_sell = [portfolio_df.loc[date, "Portfolio_Value"] for date in dates_sell]

plt.scatter(dates_buy, values_buy, color="green", marker="^", s=100, label="BUY")
plt.scatter(dates_sell, values_sell, color="red", marker="v", s=100, label="SELL")

plt.title(f"Wykres 9: Zmiana wartości portfela w czasie (Zyskowne: {profits}, Stratne: {losses}, Skuteczność: {success_rate:.2%})")
plt.xlabel("Data")
plt.ylabel("Wartość portfela")
plt.legend()
plt.grid()
plt.show()

