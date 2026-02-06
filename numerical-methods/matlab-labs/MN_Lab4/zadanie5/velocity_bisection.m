function [xvec,xdif,xsolution,ysolution,iterations] = velocity_bisection()
% Wyznacza miejsce zerowe funkcji velocity_difference metodą bisekcji.
% xvec - wektor z kolejnymi przybliżeniami miejsca zerowego, gdzie xvec(1)= (a+b)/2
% xdif - wektor różnic kolejnych przybliżeń miejsca zerowego
%   xdif(i) = abs(xvec(i+1)-xvec(i));
% xsolution - obliczone miejsce zerowe
% ysolution - wartość funkcji velocity_difference wyznaczona dla t=xsolution
% iterations - liczba iteracji wykonana w celu wyznaczenia xsolution

a = 1; % lewa granica przedziału poszukiwań miejsca zerowego
b = 40; % prawa granica przedziału poszukiwań miejsca zerowego
ytolerance = 1e-12; % tolerancja wartości funkcji w przybliżonym miejscu zerowym.
% Warunek abs(f1(xsolution))<ytolerance określa jak blisko zera ma znaleźć
% się wartość funkcji w obliczonym miejscu zerowym funkcji f1(), aby obliczenia
% zostały zakończone.
max_iterations = 1000; % maksymalna liczba iteracji wykonana przez alg. bisekcji

fa = velocity_difference(a);
fb = velocity_difference(b);

xvec = [];
xdif = [];
xsolution = Inf;
ysolution = Inf;
iterations = max_iterations;


    for ii = 1:max_iterations
        c = (a + b) / 2;
        fc = velocity_difference(c);
        xvec(end+1,1) = c;
        
        if ii > 1
            xdif(end+1,1) = abs(xvec(end) - xvec(end-1));
        end
        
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
    
    % Górny wykres - przybliżenia
    subplot(2,1,1);
    plot(xvec, '-o');
    title('Kolejne przybliżenia miejsca zerowego');
    xlabel('Iteracja');
    ylabel('Przybliżenie x');
    grid on;
    
    % Dolny wykres - różnice (log)
    subplot(2,1,2);
    semilogy(xdif, '-o');
    title('Zmiana przybliżeń (log)');
    xlabel('Iteracja');
    ylabel('|x_{i+1} - x_i|');
    grid on;

    saveas(gcf, 'zadanie5.png')
end

function velocity_delta = velocity_difference(t)
% t - czas od startu rakiety

u = 2000;
m0 = 150000;
q = 2700;
g = 1.622;
M = 700;

if t <= 0
    error('Błąd! Czas musi być większy od 0');
end

value = m0/(m0-(q*t));
ve = u * log(value) - g*t;

velocity_delta = ve - M ;

end