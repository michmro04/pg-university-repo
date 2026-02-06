function [xvec,xdif,xsolution,ysolution,iterations] = impedance_bisection()
% Wyznacza miejsce zerowe funkcji impedance_difference metodą bisekcji.
% xvec - wektor z kolejnymi przybliżeniami miejsca zerowego, gdzie xvec(1)= (a+b)/2
% xdif - wektor różnic kolejnych przybliżeń miejsca zerowego
%   xdif(i) = abs(xvec(i+1)-xvec(i));
% xsolution - obliczone miejsce zerowe
% ysolution - wartość funkcji impedance_difference wyznaczona dla f=xsolution
% iterations - liczba iteracji wykonana w celu wyznaczenia xsolution

a = 1; % lewa granica przedziału poszukiwań miejsca zerowego
b = 10; % prawa granica przedziału poszukiwań miejsca zerowego
ytolerance = 1e-12; % tolerancja wartości funkcji w przybliżonym miejscu zerowym.
% Warunek abs(f1(xsolution))<ytolerance określa jak blisko zera ma znaleźć
% się wartość funkcji w obliczonym miejscu zerowym funkcji f1(), aby obliczenia
% zostały zakończone.
max_iterations = 1000; % maksymalna liczba iteracji wykonana przez alg. bisekcji

fa = impedance_difference(a);
fb = impedance_difference(b);

xvec = [];
xdif = [];
xsolution = Inf;
ysolution = Inf;
iterations = max_iterations;

    for ii = 1:max_iterations
        c = (a + b) / 2;
        fc = impedance_difference(c);
        
        xvec(end+1,1) = c;
        
        if ii > 1
            xdif(end+1,1) = abs(xvec(end) - xvec(end-1));
        end
        
        %sprawdzamy czy znaleźliśmy rozwiązanie
        if abs(fc) < ytolerance
            xsolution = c;
            ysolution = fc;
            iterations = ii;
            break
        end
        
        if fa * fc < 0
            b = c;
            fb = fc;
        else
            a = c;
            fa = fc;
        end
    end
    
    %wykresy
    subplot(2,1,1);
    plot(xvec, '-o');
    title('Kolejne przybliżenia miejsca zerowego');
    xlabel('Iteracja');
    ylabel('Przybliżenie x');
    grid on;
    
    subplot(2,1,2);
    semilogy(xdif, '-o');
    title('Zmiana przybliżeń (log)');
    xlabel('Iteracja');
    ylabel('|x_{i+1} - x_i|');
    grid on;

    saveas(gcf, 'zadanie2.png')
end


function impedance_delta = impedance_difference(f)

R = 525;
C = 7e-5;
L = 3;
M = 75;

if f <= 0
   error('Błąd! Częstotliwośc musi być większyod zera.') 
end

value = 2*pi*f;
Z_mod = 1/(sqrt((1/R)^2 + (value*C-(1/(value*L)))^2));

impedance_delta = Z_mod - M;

end