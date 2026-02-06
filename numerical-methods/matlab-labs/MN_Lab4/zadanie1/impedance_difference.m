function impedance_delta = impedance_difference(f)
% Wyznacza moduł impedancji równoległego obwodu rezonansowego RLC pomniejszoną o wartość M.
% f - częstotliwość

R = 525;
C = 7e-5;
L = 3;
M = 75;

if f <= 0
   error('Błąd! Częstotliwośc musi być większy od zera.') 
end

value = 2*pi*f;
Z_mod = 1/(sqrt((1/R)^2 + (value*C-(1/(value*L)))^2));

impedance_delta = Z_mod - M;

end