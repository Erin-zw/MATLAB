function [ordered_pts, pose, reprojection_error] = match_target_points(detected_pts, XXw, camera_params)
% MATCH_TARGET_POINTS - 从无序的2D点中匹配3D靶标点并计算位姿 (智能筛选版)

    num_pts = size(detected_pts, 1);
    if num_pts ~= size(XXw, 1)
        error('检测到的点数与模型点数不匹配');
    end

    % --- 步骤1: 预计算3D锚点星座的几何不变量 ---
    anchor_indices_3d = [14, 15, 16];
    anchor_pts_3d = XXw(anchor_indices_3d, :);
    
    % 计算3D锚点三角形三边的平方长度
    d_sq_3d(1) = sum((anchor_pts_3d(1,:) - anchor_pts_3d(2,:)).^2); % 14-15
    d_sq_3d(2) = sum((anchor_pts_3d(2,:) - anchor_pts_3d(3,:)).^2); % 15-16
    d_sq_3d(3) = sum((anchor_pts_3d(3,:) - anchor_pts_3d(1,:)).^2); % 16-14
    d_sq_3d = sort(d_sq_3d); % 排序以保证一致性
    
    % 计算边长比例作为不变量
    ratios_3d = [d_sq_3d(1)/d_sq_3d(3), d_sq_3d(2)/d_sq_3d(3)];
    
    % --- 步骤2: 筛选候选锚点 ---
    all_triplets_indices = nchoosek(1:num_pts, 3);
    num_triplets = size(all_triplets_indices, 1);
    
    min_overall_error = inf;
    best_ordering = [];
    best_pose = rigid3d;
    
    valid_candidates_found = 0;

    for i = 1:num_triplets
        candidate_indices_2d = all_triplets_indices(i, :);
        candidate_pts_2d_tri = detected_pts(candidate_indices_2d, :);

        % 计算2D候选三角形三边的平方长度
        d_sq_2d(1) = sum((candidate_pts_2d_tri(1,:) - candidate_pts_2d_tri(2,:)).^2);
        d_sq_2d(2) = sum((candidate_pts_2d_tri(2,:) - candidate_pts_2d_tri(3,:)).^2);
        d_sq_2d(3) = sum((candidate_pts_2d_tri(3,:) - candidate_pts_2d_tri(1,:)).^2);
        d_sq_2d = sort(d_sq_2d);
        
        % 避免除以零
        if d_sq_2d(3) < 1e-6, continue; end
        
        % 计算2D边长比例
        ratios_2d = [d_sq_2d(1)/d_sq_2d(3), d_sq_2d(2)/d_sq_2d(3)];
        
        % 【核心筛选步骤】比较比例
        ratio_tolerance = 0.1; % 容差，可以根据噪声和畸变调整
        if norm(ratios_2d - ratios_3d) < ratio_tolerance
            
            valid_candidates_found = valid_candidates_found + 1;

            % --- 步骤3: 只对有效候运行P3P和验证 ---
            possible_id_perms = perms(1:3);
            for p = 1:size(possible_id_perms, 1)
                perm = possible_id_perms(p, :);
                current_anchor_pts_2d = candidate_pts_2d_tri(perm, :);
                
                try
                    [poses, ~] = estworldpose(current_anchor_pts_2d, anchor_pts_3d, camera_params, 'MaxReprojectionError', 5);
                catch
                    continue;
                end
                
                if isempty(poses), continue; end
                
                for k = 1:length(poses)
                    current_pose = poses(k);
                    projected_pts = worldToImage(camera_params, current_pose.Rotation, current_pose.Translation, XXw);
                    dist_matrix = pdist2(projected_pts, detected_pts);
                    [min_dists, temp_ordering_indices] = min(dist_matrix, [], 2);
                    
                    if length(unique(temp_ordering_indices)) == num_pts
                        current_error = sum(min_dists);
                        if current_error < min_overall_error
                            min_overall_error = current_error;
                            best_ordering = temp_ordering_indices;
                            best_pose = estworldpose(detected_pts(best_ordering,:), XXw, camera_params, 'InitialPose', current_pose);
                        end
                    end
                end
            end
        end
    end
    
    fprintf('筛选后找到 %d 个有效候选锚点进行验证。\n', valid_candidates_found);
    
    if ~isempty(best_ordering)
        ordered_pts = detected_pts(best_ordering, :);
        pose = best_pose;
        reprojection_error = min_overall_error / num_pts;
    else
        ordered_pts = [];
        pose = rigid3d;
        reprojection_error = inf;
    end
end