function mre = calculate_mean_reprojection_error(xx_ideal, xx_observed)
    if ~isequal(size(xx_ideal), size(xx_observed))
        error('Input matrices must have the same dimensions.');
    end
    n_points = size(xx_ideal, 2);
    errors_sq = sum((xx_ideal - xx_observed).^2, 1); % Squared Euclidean distance for each point
    mre = sum(sqrt(errors_sq)) / n_points;
end