%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% NUMMATCHES    How many image points have found a model point match?
%     NUM = numMatches(ASSIGNMAT)
%         ASSIGNMAT is an image to model assignment matrix.  The last
%         row and column of ASSIGNMAT are slack, and are used to indicate
%         no match for that row or column. Image point number I matches
%         model point number M if ASSIGNMAT(I,M) is strictly greater
%         than all other entries in row I and column M of ASSIGNMAT.
%         NUM returns the number of matching points.
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

function num = numMatches(assignMat)

num = 0;

nrows = size(assignMat,1);
ncols = size(assignMat,2);
nimgpnts  = nrows - 1;
nmodpnts = ncols - 1;

for k = 1 : nmodpnts
    [vmax imax] = max(assignMat(:,k));                  % Max value in column k.

    if imax == nrows
        continue;                       % Slack value is maximum in this column.
    end;

    if all(vmax > assignMat(imax,[1:k-1,k+1:ncols]))
        num = num + 1;              % This value is maximal in its row & column.
    end
end

return;