%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% 
% Normalize across rows and columns to find an assignment matrix (a 
% doubly stochastic matrix).
%
% This version treats the slack row and column differently from other rows
% and columns: the slack values are not normalized with respect to other
% slack values, only with respect to the nonslack values.  This may work
% better than the original Sinkhorn algorithm which treats all rows and
% columns identically.  This is true primarily when there needs to be more
% than one assignment to a slack row or column.  I.e., when there are two
% or more missing image points or model points.
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

function normalizedMat = sinkhornSlack(M)

iMaxIterSinkhorn=60;  % In PAMI paper
fEpsilon2 = 0.001; % Used in termination of Sinkhorn Loop.

iNumSinkIter = 0;
[nbRows, nbCols] = size(M);

fMdiffSum = fEpsilon2 + 1;  % Set "difference" from last M matrix above 
                            % the loop termination threshold.

while(abs(fMdiffSum) > fEpsilon2 & iNumSinkIter < iMaxIterSinkhorn)
    Mprev = M;  % Save M from previous iteration to test for loop termination

    % Col normalization (except outlier row - do not normalize col slacks 
    % against each other)
    McolSums = sum(M, 1); % Row vector.
    McolSums(nbCols) = 1; % Don't normalize slack col terms against each other.
    McolSumsRep = ones(nbRows,1) * McolSums ;
    M = M ./ McolSumsRep;

    % Row normalization (except outlier row - do not normalize col slacks 
    % against each other)
    MrowSums = sum(M, 2); % Column vector.
    MrowSums(nbRows) = 1; % Don't normalize slack row terms against each other.
    MrowSumsRep = MrowSums * ones(1, nbCols);   
    M = M ./ MrowSumsRep;

    iNumSinkIter=iNumSinkIter+1;
    fMdiffSum=sum(abs(M(:)-Mprev(:)));
end

normalizedMat = M;

return