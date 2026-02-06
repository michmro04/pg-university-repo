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