function plot_circles(circles, a, b)
    figure;
    axis equal;    %jednakowa skala dla x i dla y
    axis([0 a 0 b]);    %ograniczenie wymiraów do prostokąta
    hold on;    %wiele ogręgów na wykresie
    for i = 1:size(circles, 1)
        X = circles(i, 1);
        Y = circles(i, 2);
        R = circles(i, 3);
        plot_circle(X, Y, R);
        %pause(0.1); %opcjonalne spowolnienie rysowania
    end
    hold off;
end

function plot_circle(X, Y, R)
    theta = linspace(0, 2 * pi, 100);
    x = X + R * cos(theta);
    y = Y + R * sin(theta);
    plot(x, y, 'b', 'LineWidth', 1.5);
end
