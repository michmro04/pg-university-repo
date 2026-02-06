function [Edges, I, B, A, b, r] = page_rank()
    
Edges = [1,1,2,2,2,3,3,3,4,4,5,5,6,6,7;
             4,6,3,4,5,5,6,7,5,6,4,6,4,7,6];
    n = 7;
    I = speye(n);
    
    B = sparse(Edges(2,:), Edges(1,:), 1, n, n);

    diagonalValues = 1 ./  sum(Edges(1, :) == (1:n)', 2);
    A = spdiags(diagonalValues, 0, n, n);
    
    d = 0.85;
    value = (1-d)/n;
    b = value * ones(n,1);
    
    M = sparse(I - d*B*A);
    r = M\b;

    % wykres:
    bar(r);
    title('PageRank');
    xlabel('Strona');
    ylabel('Wskaźnik PakeRank');
end