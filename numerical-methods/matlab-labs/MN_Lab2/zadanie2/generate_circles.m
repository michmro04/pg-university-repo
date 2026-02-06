function [circle_areas, circles, a, b, r_max] = generate_circles(n_max)
    a = rand * (250 - 150) + 150;
    b = rand * (100-50) + 50
    r_max = rand * (50 - 20) + 20
    area_rect = a * b;

    circles = zeros(n_max, 3);
    circle_areas = zeros(n_max, 1);
    n = 0;

    while n < n_max
        R = rand * r_max;
        X = rand * (a - 2 * R) + R;
        Y = rand * (b - 2 * R) + R;

        isValid = true;
        for i = 1:n
            d = sqrt((X - circles(i, 1))^2 + (Y - circles(i, 2))^2);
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
            areas = pi * circles(1:n, 3).^2; % Pola kół
            circle_areas(n) = sum(areas) / area_rect * 100;
        end
    end

    % wykres
    figure;
    plot(circle_areas, '-o', 'LineWidth', 1.5);
    xlabel('Liczba dodanych okręgów');
    ylabel('Stosunek pól kół do pola prostokąta [%]');
    title('Skumulowany stosunek sumy pól kół do pola prostokąta');
    grid on;

    saveas(gcf, 'zadanie2.png');

    circle_areas = circle_areas';
end
