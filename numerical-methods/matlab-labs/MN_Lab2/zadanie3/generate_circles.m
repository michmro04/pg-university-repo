function [rand_counts, counts_mean, circles, a, b, r_max] = generate_circles(n_max)
    a = rand * (250 - 150) + 150;
    b = rand * (100-50) + 50
    r_max = rand * (50 - 20) + 20
    area_rect = a * b;

    circles = zeros(n_max, 3);
    circle_areas = zeros(n_max, 1);
    rand_counts = zeros(1, n_max);
    counts_mean = zeros(1, n_max);

    n = 0;

    while n < n_max
        rand_count = 0;
        while true
            rand_count = rand_count + 1;
            R = rand * r_max;
            X = rand * (a - 2 * R) + R;
            Y = rand * (b - 2 * R) + R;

            isValid = true;
            for i = 1:n
                d = sqrt((X - circles(i, 1))^2 + (Y - circles(i, 2))^2); %odleglosc miedzy srodkami kol
                r_other = circles(i, 3);

                if d < (R + r_other) || d < abs(R - r_other)
                    isValid = false;
                    break;
                end
            end

            if X - R < 0 || X + R > a || Y - R < 0 || Y + R > b
                isValid = false;
            end

            if isValid
                n = n + 1;
                circles(n, :) = [X, Y, R];

                areas = pi * circles(1:n, 3).^2;
                circle_areas(n) = sum(areas) / area_rect * 100;
                break;
            end
        end

        rand_counts(n) = rand_count;
        counts_mean(n) = mean(rand_counts(1:n));
    end

    %wykres
    figure;

    subplot(2,1,1);
    plot(rand_counts, '-o', 'LineWidth', 1.5);
    title('Liczba prób dla każdego okręgu');
    xlabel('Numer okręgu');
    ylabel('Liczba prób');
    grid on;

    subplot(2,1,2);
    plot(counts_mean, '-o', 'LineWidth', 1.5);
    title('Średnia liczba prób');
    xlabel('Numer okręgu');
    ylabel('Średnia liczba prób');
    grid on;

    saveas(gcf, 'zadanie3.png');
end
