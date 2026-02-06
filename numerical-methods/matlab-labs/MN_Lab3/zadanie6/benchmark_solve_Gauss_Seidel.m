function [A,b,x,vec_loop_times,vec_iteration_count] =...
        benchmark_solve_Gauss_Seidel(vN)
% Pomiar wydajności metody Gaussa-Seidla dla length(vN) równań macierzowych,
% przy czym liczba zmiennych i-tego równania wynosi vN(i).
% A - tablica komórkowa zawierająca zestaw macierzy A do równania macierzowego
%       A{i}*x{i}=b{i}, gdzie size(A{i},1) = vN(i)
% b - tablica komórkowa prawych stron równań A{i}*x{i}=b{i}
% x - tablica komórkowa z rozwiązaniami równań A{i}*x{i}=b{i}
% vec_loop_times(i) - czas wyznaczenia i-tego rozwiązania metodą Gaussa-Seidla
% vec_iterations_count(i) - liczba iteracji wykonana przy wyznaczeniu
%       i-tego rozwiązania metodą Gaussa-Seidla


vec_loop_times = zeros(1,length(vN));
vec_iteration_count = zeros(1,length(vN));

for i=1:length(vN)
    N = vN(i);

    [A{i},b{i}] = generate_matrix(N);
    x{i} = ones(N,1);


    %%%%%%%%
    L{i} = tril(A{i},-1);
    U{i} = triu(A{i}, 1);
    D{i} = diag(diag(A{i}));
    
    T{i} = A{i} - U{i};
    w{i} = (D{i} + L{i}) \ b{i};

    iteration_count = 0;
    inorm = 1e22;
    tic
    while(inorm>1e-12 && iteration_count<1000)
        %%%%%%%%
       iteration_count = iteration_count+1;
       x{i} = -T{i}\(U{i}*x{i}) + w{i};
       inorm = norm(A{i} * x{i} - b{i});  
        
    end
    vec_loop_times(i) = toc;
    vec_iteration_count(i) = iteration_count;
end

%%%%%%%%

figure;

subplot(2,1,1);
plot(vN, vec_loop_times, '-o', 'LineWidth', 1.5);
title('Metoda Gaussa-Seidla');
ylabel('Czas obliczeń');
xlabel('Rozmiar macierzy');
grid on;

subplot(2,1,2);
plot(vN, vec_iteration_count, '-o', 'LineWidth', 1.5);
title('Metoda Gaussa-Seidla');
ylabel('Ilosc iteracji');
xlabel('Rozmiar macierzy');
grid on;

saveas(gcf, 'zadanie6.png');


end