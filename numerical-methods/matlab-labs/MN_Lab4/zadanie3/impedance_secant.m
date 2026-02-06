function [xvec,xdif,xsolution,ysolution,iterations] = impedance_secant()
    % Wyznacza miejsce zerowe funkcji impedance_difference metodą siecznych.
    % xvec - wektor z kolejnymi przybliżeniami miejsca zerowego;
    %   xvec(1)=x2 przy założeniu, że x0 i x1 są punktami startowymi
    % xdif - wektor różnic kolejnych przybliżeń miejsca zerowego
    %   xdif(i) = abs(xvec(i+1)-xvec(i));
    % xsolution - obliczone miejsce zerowe
    % ysolution - wartość funkcji impedance_difference wyznaczona dla f=xsolution
    % iterations - liczba iteracji wykonana w celu wyznaczenia xsolution
    
    x0 = 1; % pierwszy punkt startowy metody siecznych
    x1 = 10; % drugi punkt startowy metody siecznych
    ytolerance = 1e-12;% tolerancja wartości funkcji w przybliżonym miejscu zerowym.
    % Warunek abs(f1(xsolution))<ytolerance określa jak blisko zera ma znaleźć
    % się wartość funkcji w obliczonym miejscu zerowym funkcji f1(), aby obliczenia
    % zostały zakończone.
    max_iterations = 1000; % maksymalna liczba iteracji wykonana przez alg. bisekcji
    
    f0 = impedance_difference(x0);
    f1 = impedance_difference(x1);
    
    xvec = [];
    xdif = [];
    xsolution = Inf;
    ysolution = Inf;
    iterations = max_iterations;
    
    for ii=1:max_iterations
        x2 = x1 - (f1*(x1-x0)/(f1-f0));
        f2 = impedance_difference(x2);
        
        xvec(end+1,1) = x2;
       
        if ii > 1
                xdif(end+1, 1) = abs(xvec(end) - xvec(end-1));
        end
        
        if(abs(f2)<ytolerance)
              xsolution = x2;
              ysolution = f2;
              iterations = ii;
              break
         end
    
         x0 = x1;
         f0 = f1;
         x1 = x2;
         f1 = f2;
    end
    
    figure;

    subplot(2,1,1);
    plot(xvec, '-o');
    title('Kolejne przybliżenia miejsca zerowego (metoda siecznych)');
    xlabel('Iteracja');
    ylabel('Przybliżenie x');
    grid on;

    subplot(2,1,2);
    semilogy(xdif, '-o');
    title('Zmiana przybliżeń (log)');
    xlabel('Iteracja');
    ylabel('|x_{i+1} - x_i|');
    grid on;
    
    saveas(gcf, 'zadanie3.png');   
end

function impedance_delta = impedance_difference(f)

R = 525;
C = 7e-5;
L = 3;
M = 75;

if f <= 0
   error('Błąd! Częstotliwośc musi być wiekszy od zera.') 
end

value = 2*pi*f;
Z_mod = 1/(sqrt((1/R)^2 + (value*C-(1/(value*L)))^2));

impedance_delta = Z_mod - M;

end