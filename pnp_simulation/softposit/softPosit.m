function [rot, trans, assignMat, projWorldPts, foundPose, stats] = ...
    softPosit(imagePts, imageAdj, worldPts, worldAdj, beta0, noiseStd, ...
              initRot, initTrans, focalLength, dispLevel, kickout, center)

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Check inputs.
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

msg = nargchk(11, 12, nargin);
if (~isempty(msg))
        error(strcat('ERROR: ', msg));
end

clear msg;

if nargin == 11 % image coordinates are already centered, center is not given
        center = [0, 0];
end


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Initialize.
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

stats = [];  

% Alpha should be set to the maximum allowed squared distance between an
% image point and the matching projected model point.  This should be a
% function of the noise level in the image.  With normally distributed
% x and y noise of mean zero and standard deviation noiseStd, the squared
% distance between a true 2D point and the measured 2D point has a
% chi-squared distribution with 2 degrees of freedom.  Thus, to ensure
% with probability 0.99 that a measured point is allowed to match to a
% true point, we should take alpha = 9.21*noiseStd^2. See Hartley &
% Zisserman, Multiple View Geometry, p. 103 & p. 550.  A value of 1 is 
% added to this to account for possible roundoff errors.
alpha = 9.21*noiseStd^2 + 1;

maxDelta = sqrt(alpha)/2;          % Max allowed error per world point.

betaFinal = 0.5;                   % Terminate iteration when beta == betaFinal.
betaUpdate = 1.05;                 % Update rate on beta.
epsilon0 = 0.01;                   % Used to initialize assignement matrix.

maxCount = 2;
minBetaCount = 20;

nbImagePts = size(imagePts, 1);    % Number of image points (M below).
nbWorldPts = size(worldPts, 1);    % Number of world points (N below).

minNbPts = min([nbImagePts;nbWorldPts]);
maxNbPts = max([nbImagePts;nbWorldPts]);
scale = 1/(maxNbPts + 1);

% Convert to normalized image coordinates. With normalized coordinates, (0,0)
% is the point where the optic axis penetrates the image, and the focal length
% is 1.
centeredImage(:,1) = (imagePts(:,1) - center(1))/focalLength;
centeredImage(:,2) = (imagePts(:,2) - center(2))/focalLength;

imageOnes = ones(nbImagePts, 1);   % Column M-vector.

% The homogeneous world points -- append a 1 to each 3-vector. An Nx4 matrix.
worldOnes = ones(nbWorldPts, 1);   % Column N-vector.
homogeneousWorldPts = [worldPts, worldOnes];

% Initial rotation and translation as passed into this function.
rot = initRot;
trans = initTrans;
if ismember(dispLevel,[5,6])
    disp(' '); disp('Initial transformation:'); rot, trans
end

% Initialize the depths of all world points based on initial pose.
wk = homogeneousWorldPts * [rot(3,:)/trans(3), 1]';

% Draw a picture of the model on the original image plane.
projWorldPts = proj3dto2d(worldPts, rot, trans, focalLength, 1, center);
if ismember(dispLevel,[4,5,6])
    % plotImages(imagePts, imageAdj, projWorldPts, worldAdj);
    plot2dPts(imagePts, 'r.-', 'FigNum', 1, 'AdjMat', imageAdj, ...
              'Name', 'Original image', 'Axis', 300);
    plot2dPts(projWorldPts, 'b.-', 'Overlay', 'AdjMat', worldAdj, ...
              'Name', 'Projected model', 'Axis', 'Freeze');
end

% First two rows of the camera matrices (for both perspective and SOP).  Note:
% the scale factor is s = f/Tz = 1/Tz since f = 1.  These are column 4-vectors.
r1T = [rot(1,:)/trans(3), trans(1)/trans(3)]';
r2T = [rot(2,:)/trans(3), trans(2)/trans(3)]';

betaCount = 0;
poseConverged = 0;
assignConverged = 0;
foundPose = 0;
beta = beta0;

% The assignment matrix includes a slack row and slack column.
assignMat = ones(nbImagePts+1,nbWorldPts+1) + epsilon0;


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Deterministic annealing loop.
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

while beta < betaFinal & ~assignConverged

    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    % Given the current pose and w[i], compute the distance matrix, d[j,k].
    % d[j,k] is the squared distance between the j-th corrected SOP image
    % point and the SOP projection of the k-th scene point.
    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

    % SOP (weak perspective projection) of world points.
    projectedU = homogeneousWorldPts * r1T;          % Column N-vector.
    projectedV = homogeneousWorldPts * r2T;          % Column N-vector.

    % MxN matrices with identical rows equal to the X (replicatedProjectedU)
    % and Y (replicatedProjectedV) SOP projections of the world points.  The
    % number of rows M is equal to the number of image points.
    replicatedProjectedU = imageOnes * projectedU';
    replicatedProjectedV = imageOnes * projectedV';

    % For all possible pairings of image to world points, map the
    % perspective image point into the corrected SOP image point using
    % the world point's current estimate of w[i].  Here, j is the index of
    % an image point and k is the index of a world point.  wkxj is an
    % MxN  matrix where the j-th,k-th entry is w[k]*x[j]/f.  wkyj is an
    % MxN matrix where the j-th,k-th entry is w[k]*y[j]/f.
    wkxj = centeredImage(:,1) * wk';
    wkyj = centeredImage(:,2) * wk';

    % distMat[j,k] = d[j,k]^2.  The focalLength^2 term here maps the distances
    % back to the original (unnormalized) image, so distances are in terms
    % of original pixels.
    distMat = focalLength*focalLength*((replicatedProjectedU - wkxj).^2 + ...
                                       (replicatedProjectedV - wkyj).^2);
    if ismember(dispLevel,[5,6])
        disp(' '); disp('Distance matrix ='); disp(distMat);
    end

    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    % Use the softAssign algorithm to compute the best assignment of image to
    % world points based on the computed distances.  The use of alpha 
    % determines when to favor assignments instead of use of slack.
    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

    assignMat(1:nbImagePts, 1:nbWorldPts) = scale*exp(-beta*(distMat - alpha));
    assignMat(1:nbImagePts+1,nbWorldPts+1) = scale;
    assignMat(nbImagePts+1,1:nbWorldPts+1) = scale;
    % assignMat = sinkhornSlack(assignMat); % Don't normalize slack row and col.
    assignMat = sinkhornImp(assignMat);    % My "improved" Sinkhorn.

    if ismember(dispLevel,[5,6])
        disp(' '); disp('Processed assignment matrix ='); disp(assignMat);
    end

    % About how many matching model points do we currently have?
    numMatchPts = numMatches(assignMat);
    sumNonslack = sum(sum(assignMat(1:nbImagePts,1:nbWorldPts)));

    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    % Use POSIT to calculate the pose that minimizes the objective function
    % (equation (10), the weighted sum of the differences between corrected
    % image points and SOP's of the corresponding world points), given the
    % current assignment.  The pose parameters and the w[i] are iteratively
    % updated until some convergence criterion is satisfied.
    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

    % Compute Sum{k=1,N}(m'[k]S[k]S[k]^T) -- this is used in equations (11) and
    % (12) in the paper, and below in the POSIT loop, to compute an optimal
    % pose.  In the paper, L == sumSkSkT.
    %     First, compute the sum of the elements w/in each column,
    % ignoring the slack row and column. This is a row N-vector.
    summedByColAssign = sum(assignMat(1:nbImagePts, 1:nbWorldPts), 1);
    %     Now, compute the 4x4 matrix L.
    sumSkSkT = zeros(4, 4);
    for k = 1:nbWorldPts
        sumSkSkT = sumSkSkT + summedByColAssign(k) * ...
                        homogeneousWorldPts(k,:)' * homogeneousWorldPts(k,:);
    end

    if cond(sumSkSkT) > 1e10
        disp('sumSkSkT is ill-conditioned, termininating search.');
        return;
    end

    objectMat = inv(sumSkSkT);                           % Inv(L), a 4x4 matrix.

    poseConverged = 0;                              % Initialize for POSIT loop.
    count = 0;

    % Save the previouse pose vectors for convergence checks.
    r1Tprev = r1T;
    r2Tprev = r2T;

    % POSIT loop.  We put a cap on number of steps here, so at first it does
    % not converge.  We currently do just one iteration of POSIT.  When the
    % annealing temperature is slow enough, one iteration of POSIT is 
    % sufficient since the assigments and pose will converge simultaneously.
    % while ~poseConverged & count < maxCount

        % Compute the term in the equation for the optimal pose vectors (M and
        % N in equations (11) and (12) in the paper) that depends on the current
        % assigment and the w[i]. These are Sum{all j,k}(m[j,k]w[k]x[j]S[k]) and
        % Sum{all j,k}(m[j,k]w[k]y[j]S[k]).  Here, (w[k]x[j],w[k]y[j]) is our 
        % best estimate of the SOP of the k-th scene point whose homogeneous 
        % perspective image coordinate is (x[j],y[j]).
        weightedUi = zeros(4,1);                    % column vector
        weightedVi = zeros(4,1);                    % column vector
        for j = 1:nbImagePts
            for k = 1:nbWorldPts
                weightedUi = weightedUi + assignMat(j,k) * wk(k) * ...
                                 centeredImage(j,1) * homogeneousWorldPts(k,:)';
                weightedVi = weightedVi + assignMat(j,k) * wk(k) * ...
                                 centeredImage(j,2) * homogeneousWorldPts(k,:)';
            end % for k
        end % for j

        % Compute the pose vectors. M = s(R1,Tx) and N = s(R2,Ty) where the
        % scale factor is s = f/Tz, and f = 1.  These are column 4-vectors.
        r1T= objectMat * weightedUi;               % M
        r2T = objectMat * weightedVi;              % N

        % Compute the rotation matrix and translation vector corresponding to
        % the computed pose vectors.
        if 1  % Chang & Tsai calculation of R and T.
            [U, S, V] = svd([r1T(1:3)'; r2T(1:3)']');
            A = U * [1 0; 0 1; 0 0] * V';
            r1 = A(:,1);
            r2 = A(:,2);
            r3 = cross(r1,r2);
            Tz = 2 / (S(1,1) + S(2,2));
            Tx = r1T(4) * Tz;
            Ty = r2T(4) * Tz;
            r3T= [r3; Tz];
        else 
            % Standard calculation of R and T.  The rotation matrix may not be
            % orthonormal.  The object must distort when the rotation matrix
            % is not orthonormal.
            r1TSquared = r1T(1)*r1T(1) + r1T(2)*r1T(2)+ r1T(3)*r1T(3);
            r2TSquared = r2T(1)*r2T(1) + r2T(2)*r2T(2)+ r2T(3)*r2T(3);
            Tz = sqrt(2/(r1TSquared+r2TSquared));   % Chang & Tsai's suggestion.
            r1N = r1T*Tz;                   % Column 4-vectors: (R1,Tx).
            r2N = r2T*Tz;                   %                   (R2,Ty).
            r1 = r1N(1:3);                  % Three rows of the rotation matrix.
            r2 = r2N(1:3);
            r3 = cross(r1,r2);
            r3T= [r3; Tz];                  % Column 4-vector: (R3,Tz).
            Tx = r1N(4);
            Ty = r2N(4);
        end 

        % Make the pose vectors consistent with the new rotation matrix.
        % These are column 4-vectors.
        r1T = [r1; Tx]/Tz;
        r2T = [r2; Ty]/Tz;

        % Compute updated estimates for the w[i] (the third homogeneous
        % coordinate of the perspective image points).  The improved w[i] are
        % used above to map (correct) the perspective image coordinates into
        % the corresponding scaled orthographic projection image coordinates.
        wk = homogeneousWorldPts * r3T /Tz;

        % Determine if the pose as computed by POSIT has converged.
        % The pose is considered to have converged when the sum of the
        % weighted distances between the corrected SOP image points and
        % the SOP's of the world points is less than some threshold.
        % This distance is in terms of pixels in the original image
        % coordinate frame.
        delta = sqrt(sum(sum(assignMat(1:nbImagePts,1:nbWorldPts) ...
                                        .* distMat))/nbWorldPts);
        poseConverged = delta < maxDelta;

        if ismember(dispLevel,[3,4,5,6])
            % Display some information about the state of the iteration.
            disp(['betaCount = ' num2str(betaCount) ...
                  ', beta = ' num2str(beta) ...
                  ', delta = ' num2str(delta) ...
                  ', poseConverged = ' num2str(poseConverged) ...
                  ', numMatchPts = ' num2str(numMatchPts) ...
                  ', sumNonslack = ' num2str(sumNonslack) ]);
        end

        if ismember(dispLevel,[4,5,6]) 
            pause; 
        end

        % Save some information for use by the calling routine.
        stats(betaCount+1,1) = beta;
        stats(betaCount+1,2) = delta;
        stats(betaCount+1,3) = numMatchPts/nbWorldPts;
        stats(betaCount+1,4) = sumNonslack/nbWorldPts;
        stats(betaCount+1,5) = sum([(r1T-r1Tprev)' (r2T-r2Tprev)'].^2);

        count = count + 1;                         % Number of POSIT iterations.

    % end % of POSIT loop

    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    % Updates for deterministic annealing and checks for convergence.
    %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

    % Update the "annealing temperature" and determine if the assignments
    % have converged.
    beta = betaUpdate * beta;
    betaCount = betaCount + 1;   % Number of deterministic annealing iterations.
    assignConverged = poseConverged & betaCount > minBetaCount;

    % Form the best estimates for the translation vector and rotation matrix.
    trans = [Tx; Ty; Tz];
    rot = [r1'; r2'; r3'];

    if ismember(dispLevel,[5,6])
        disp(' '); disp('Current transformation:'); rot, trans
    end

    % Has the pose converged?
    foundPose = (delta < maxDelta & betaCount > minBetaCount);

    % Project the model onto the original (unnormalized) image plane.
    projWorldPts = proj3dto2d(worldPts, rot, trans, focalLength, 1, center);
    if ismember(dispLevel,[4,5,6])
        % plotImages(imagePts, imageAdj, projWorldPts, worldAdj);
        plot2dPts(imagePts, 'r.-', 'FigNum', 1, 'AdjMat', imageAdj, ...
                  'Name', 'Original image');
        plot2dPts(projWorldPts, 'b.-', 'Overlay', 'AdjMat', worldAdj, ...
                  'Name', 'Projected model');
    end

    % Perform the "early restart" test.
    r = numMatchPts/kickout.numMatchable;
    if r < kickout.rthldfbeta(betaCount)
        if ismember(dispLevel,[3,4,5,6])
            disp(['Early restart: r = ' num2str(r) ' < r*(' ...
                   num2str(betaCount) ') = ' ...
                   num2str(kickout.rthldfbeta(betaCount))]);
        end
        return;
    end

end % of Deterministic annealing loop

if poseConverged
    % Draw a picture showing the initial and final pose of the model.
    initProjWorldPts = proj3dto2d(worldPts, initRot, initTrans, ...
                                  focalLength, 1, center);
    finalProjWorldPts = proj3dto2d(worldPts,rot,trans,focalLength,1,center);
    plot2dPts(initProjWorldPts, 'g.-', 'FigNum', 5, 'AdjMat', worldAdj, ...
              'Axis', 'Auto');
    plot2dPts(finalProjWorldPts, 'b.-', 'Overlay', 'AdjMat', worldAdj);
    plot2dPts(imagePts, 'r.', 'Overlay', 'AdjMat', imageAdj);
    axis(axis+[-50 50 -50 50]);                    % Expand the axis a little.
    set(gca,'XTick',[])
    set(gca,'YTick',[])
    print('-depsc','-f5',['poses' num2str(fix(rand*1000)) '.ps']);
    disp('A picture of the initial and final poses has been saved.');
end

return
