function [R_final, t_final, stats_softposit, R_srpnp, t_srpnp, srpnp_found_solution] = ...
    SRPnP1_then_SoftPosit(worldPts_Nx3, imagePts_Nx2_pixels, focalLength, principalPoint_1x2, ...
                          beta0_sp, noiseStd_sp, dispLevel_sp, kickout_sp, ...
                          imageAdj_sp, worldAdj_sp) % _sp for softPosit params

addpath others;
addpath softposit;
addpath SRPnP;

% Combines SRPnP1 for initial pose and SoftPosit for refinement.
%
% Inputs:
%   worldPts_Nx3:       Nx3 matrix of world coordinates.
%   imagePts_Nx2_pixels: Nx2 matrix of image coordinates in pixels.
%   focalLength:        Scalar, focal length in pixels.
%   principalPoint_1x2: 1x2 vector [cx, cy], principal point in pixels.
%   beta0_sp, ...:      Parameters for SoftPosit.
%   imageAdj_sp, ...:   Optional adjacency matrices for SoftPosit.
%
% Outputs:
%   R_final:            Final refined rotation matrix (3x3) from SoftPosit.
%   t_final:            Final refined translation vector (3x1) from SoftPosit.
%   stats_softposit:    Statistics from SoftPosit.
%   R_srpnp:            Initial rotation matrix from SRPnP1 (or NaN if not found).
%   t_srpnp:            Initial translation vector from SRPnP1 (or NaN if not found).
%   srpnp_found_solution: Logical, true if SRPnP1 found a solution.

% --- Default optional arguments for SoftPosit ---
if nargin < 9
    imageAdj_sp = []; % Or some default if necessary for softPosit
end
if nargin < 10
    worldAdj_sp = []; % Or some default
end

% --- Initialize outputs ---
R_final = NaN(3,3);
t_final = NaN(3,1);
stats_softposit = [];
R_srpnp = NaN(3,3);
t_srpnp = NaN(3,1);
srpnp_found_solution = false;

% --- 1. Prepare inputs for SRPnP1 ---
% SRPnP1 expects world points as 3xN and normalized image points as 2xN.

n_pts = size(worldPts_Nx3, 1);
if size(imagePts_Nx2_pixels, 1) ~= n_pts
    error('Number of world points and image points must match.');
end

XX_srpnp = worldPts_Nx3'; % Transpose to 3xN

% Normalize image points for SRPnP1
% x_norm = (u_pixel - cx) / f
% y_norm = (v_pixel - cy) / f
u_pixels = imagePts_Nx2_pixels(:,1);
v_pixels = imagePts_Nx2_pixels(:,2);
cx = principalPoint_1x2(1);
cy = principalPoint_1x2(2);

xx_normalized_srpnp = [
    (u_pixels - cx) / focalLength;
    (v_pixels - cy) / focalLength
]; % Transpose to 2xN if needed by SRPnP1, looking at SRPnP1 code it seems to expect 2xN

% --- 2. Call SRPnP1 to get initial pose ---
fprintf('Running SRPnP1 for initial pose...\n');
try
    % Note: SRPnP1 might have internal 'return' on failure,
    % so we might not always get R_srpnp, t_srpnp if it fails.
    % We'll check if they are populated.
    [R_srpnp_temp, t_srpnp_temp] = SRPnP1(XX_srpnp, xx_normalized_srpnp);

    if ~isempty(R_srpnp_temp) && ~isempty(t_srpnp_temp) && ~all(isnan(R_srpnp_temp(:))) && ~all(isnan(t_srpnp_temp(:)))
        R_srpnp = R_srpnp_temp;
        t_srpnp = t_srpnp_temp;
        srpnp_found_solution = true;
        fprintf('SRPnP1 found an initial pose.\n');
    else
        fprintf('SRPnP1 did not return a valid solution.\n');
        srpnp_found_solution = false;
        % R_srpnp, t_srpnp remain NaN, srpnp_found_solution is false
        return; % Exit if SRPnP1 fails to provide a pose
    end
catch ME_srpnp
    fprintf('Error during SRPnP1 execution: %s\n', ME_srpnp.message);
    srpnp_found_solution = false;
    % R_srpnp, t_srpnp remain NaN, srpnp_found_solution is false
    return; % Exit if SRPnP1 errors out
end

% --- 3. Call SoftPosit with the initial pose from SRPnP1 ---
if srpnp_found_solution
    fprintf('Running SoftPosit with initial pose from SRPnP1...\n');
    
    % SoftPosit inputs:
    % imagePts: Nx2 original pixel coordinates
    % imageAdj: (optional)
    % worldPts: Nx3 world coordinates
    % worldAdj: (optional)
    % beta0: scalar
    % noiseStd: scalar
    % initRot: 3x3 initial rotation
    % initTrans: 3x1 initial translation
    % focalLength: scalar
    % dispLevel: scalar
    % kickout: struct
    % center: 1x2 principal point (optional, if not provided, softPosit assumes centered imagePts if center is [0,0])

    try
        [R_final, t_final, assignMat_sp, projWorldPts_sp, foundPose_sp, stats_softposit] = ...
            softPosit(imagePts_Nx2_pixels, imageAdj_sp, worldPts_Nx3, worldAdj_sp, ...
                      beta0_sp, noiseStd_sp, R_srpnp, t_srpnp, focalLength, ...
                      dispLevel_sp, kickout_sp, principalPoint_1x2);
        
        if foundPose_sp
            fprintf('SoftPosit found a refined pose.\n');
        else
            fprintf('SoftPosit did not converge or find a pose with the given initial estimate.\n');
            % R_final and t_final might be the last attempted pose or NaN, check softPosit behavior
        end

    catch ME_softposit
        fprintf('Error during SoftPosit execution: %s\n', ME_softposit.message);
        % R_final, t_final might remain as NaN or the last value before error
    end
else
    fprintf('Skipping SoftPosit as SRPnP1 failed to provide an initial pose.\n');
end

end % End of SRPnP1_then_SoftPosit function


% --------------- You would need the SRPnP1 function here ---------------
% function [R,T] = SRPnP1( XX,xx )
% ... (paste the full SRPnP1 code here, or ensure it's on the MATLAB path)
% ... (you might need to adjust SRPnP1 if it has internal 'return' on failure
%      to ensure R and T are always assigned, e.g., to NaN, before returning)
% Example modification for SRPnP1 to always return R, T:
%{
function [R,T] = SRPnP1( XX,xx )
    R = NaN(3,3); T = NaN(3,1); % Initialize
    % ... rest of SRPnP1 code ...
    if isempty(t2s)
        fprintf('no solution!\n');
        % R and T remain NaN
        return % SRPnP1 will return NaN, NaN
    end
    % ...
    % At the end, if a solution is found, R and t are assigned.
    % If any 'return' happens before R and t are properly set, they will be NaN.
end
%}


% --------------- You would need the softPosit function here ---------------
% function [rot, trans, assignMat, projWorldPts, foundPose, stats] = ...
%    softPosit(imagePts, imageAdj, worldPts, worldAdj, beta0, noiseStd, ...
%              initRot, initTrans, focalLength, dispLevel, kickout, center)
% ... (paste the full softPosit code here, or ensure it's on the MATLAB path)
% ... (and any helper functions it uses like proj3dto2d, plot2dPts etc.)


% --------------- Example Usage (similar to your softPosit test script) ---------------
%{
% Ensure SRPnP1.m and softPosit.m (and their dependencies) are on the path

% Camera Intrinsics
focalLength_example = 1500;
principalPoint_example = [320, 240]; % Example principal point (e.g., width/2, height/2)

% SoftPosit specific parameters (from your example)
BETA0_SP = 0.0002;
NOISESTD_SP = 0; % Set to actual noise estimate if known
DISPLEVEL_SP = 0; % 0 for no display, 5 for lots of display
KICKOUT_SP.numMatchable = 7; % Adjust based on number of points
KICKOUT_SP.rthldfbeta = zeros(1,100); % Adjust as needed

% 3D World Points (Nx3)
WORLDPTS_EXAMPLE = [-0.5, -0.5, -0.5;
                     0.5, -0.5, -0.5;
                     0.5,  0.5, -0.5;
                    -0.5,  0.5, -0.5;
                    -0.5, -0.5,  0.5;
                     0.5, -0.5,  0.5;
                     0.5,  0.5,  0.5]; % Using 7 points for this example

% 2D Image Points (Nx2, in pixels) - These should correspond to WORLDPTS_EXAMPLE
% For a real test, these would be actual measurements.
% For a synthetic test, you'd project WORLDPTS_EXAMPLE with known R_gt, t_gt
% and add noise.
% Here, I'll use a placeholder. You need to provide realistic image points.
R_gt_synth = rodrigues([0.1;0.2;0.3]); % Example ground truth rotation
t_gt_synth = [0.1; -0.1; 5];         % Example ground truth translation
Xc_synth = R_gt_synth * WORLDPTS_EXAMPLE' + repmat(t_gt_synth, 1, size(WORLDPTS_EXAMPLE,1));
img_pts_proj_x = focalLength_example * Xc_synth(1,:)./Xc_synth(3,:) + principalPoint_example(1);
img_pts_proj_y = focalLength_example * Xc_synth(2,:)./Xc_synth(3,:) + principalPoint_example(2);
IMAGEPTS_EXAMPLE = [img_pts_proj_x', img_pts_proj_y'];
% Add some noise if NOISESTD_SP > 0
if NOISESTD_SP > 0
    IMAGEPTS_EXAMPLE = IMAGEPTS_EXAMPLE + randn(size(IMAGEPTS_EXAMPLE)) * NOISESTD_SP;
end


% Adjacency matrices (optional for softPosit, depends on its internal logic)
% For simplicity, let's assume they are not strictly needed or can be empty
% if your softPosit version handles it. Your example provided them.
num_world_pts = size(WORLDPTS_EXAMPLE, 1);
num_image_pts = size(IMAGEPTS_EXAMPLE, 1);
IMAGEADJ_SP_EXAMPLE = eye(num_image_pts); % Simplistic, replace with actual if needed
WORLDADJ_SP_EXAMPLE = eye(num_world_pts); % Simplistic, replace with actual if needed


% Call the combined function
[R_final_pose, t_final_pose, stats_sp, R_srpnp_init, t_srpnp_init, srpnp_success] = ...
    SRPnP1_then_SoftPosit(WORLDPTS_EXAMPLE, IMAGEPTS_EXAMPLE, focalLength_example, principalPoint_example, ...
                          BETA0_SP, NOISESTD_SP, DISPLEVEL_SP, KICKOUT_SP, ...
                          IMAGEADJ_SP_EXAMPLE, WORLDADJ_SP_EXAMPLE);

if srpnp_success
    disp('SRPnP1 Initial Pose:');
    disp('R_srpnp:'); disp(R_srpnp_init);
    disp('t_srpnp:'); disp(t_srpnp_init);
    
    if ~all(isnan(R_final_pose(:)))
        disp('SoftPosit Final Refined Pose:');
        disp('R_final:'); disp(R_final_pose);
        disp('t_final:'); disp(t_final_pose);
        
        % You can compare with R_gt_synth, t_gt_synth here if it's a synthetic test
        % err_R_srpnp = cal_pose_err([R_srpnp_init, t_srpnp_init], [R_gt_synth, t_gt_synth]);
        % err_R_final = cal_pose_err([R_final_pose, t_final_pose], [R_gt_synth, t_gt_synth]);
        % fprintf('SRPnP1 Error (R, T%%): %.4f deg, %.4f %%\n', err_R_srpnp(1), err_R_srpnp(2));
        % fprintf('SoftPosit Error (R, T%%): %.4f deg, %.4f %%\n', err_R_final(1), err_R_final(2));

    else
        disp('SoftPosit did not produce a valid final pose.');
    end
else
    disp('SRPnP1 failed to provide an initial pose.');
end
%}