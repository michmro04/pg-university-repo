function [circles, a, b, r_max] = generate_circles(n_max)
    a = rand * (250 - 150) + 150;
    b = rand * (100-50) + 50
    r_max = rand * (50 - 20) + 20
    
    circles = zeros(n_max, 3);
    n = 0;
    
    while n < n_max
        R = rand * r_max;
        X = rand * (a-2*R) + R;
        Y = rand * (b-2*R) + R;
        
        isValid = true;
        
        for i = 1:n
            d = sqrt((X - circles(i,1))^2 + (Y - circles(i,2))^2);
            r_other = circles(i,3);
            
            if d<(R + r_other) || d<abs(R-r_other)
                isValid = false
                break;
            end
        end
        
        if isValid
            n=n+1;
            circles(n,:) = [X,Y,R];
        end
    end
end
