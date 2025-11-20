function results = calculateVisionSystemParams(x_res, y_res, s_um, f_mm, D_mm, p)
% calculateVisionSystemParams: 根据相机和镜头参数计算视觉系统属性
%
% 输入参数 (Inputs):
%   x_res: 水平分辨率 (像素)
%   y_res: 垂直分辨率 (像素)
%   s_um:  像元尺寸 (单位: 微米, μm)
%   f_mm:  镜头焦距 (单位: 毫米, mm)
%   D_mm:  相机工作距离 (单位: 毫米, mm)
%   p:     目标所占视场的最小比例 (例如 0.8 表示 80%)
%
% 输出 (Outputs):
%   results: 一个包含所有计算结果的结构体 (struct)
%     .fov_x_deg:         水平视场角 (度)
%     .fov_y_deg:         垂直视场角 (度)
%     .H_x_mm:            在工作距离D时的水平视场大小 (mm)
%     .H_y_mm:            在工作距离D时的垂直视场大小 (mm)
%     .target_size_x_mm:  满足比例p的目标最小水平尺寸 (mm)
%     .target_size_y_mm:  满足比例p的目标最小垂直尺寸 (mm)
%     .sensor_width_mm:   传感器水平物理尺寸 (mm) - [中间值]
%     .sensor_height_mm:  传感器垂直物理尺寸 (mm) - [中间值]


% --- 1. 单位换算 ---
% 将像元尺寸从微米(µm)转换为毫米(mm)
s_mm = s_um / 1000;

% --- 2. 计算传感器物理尺寸 (mm) ---
sensor_width_mm = x_res * s_mm;
sensor_height_mm = y_res * s_mm;

% --- 3. 计算视场角 (FOV) ---
% 使用反正切函数 atand 直接得到角度结果
% 公式: FOV = 2 * arctan(传感器尺寸 / (2 * 焦距))
fov_x_deg = 2 * atand(sensor_width_mm / (2 * f_mm));
fov_y_deg = 2 * atand(sensor_height_mm / (2 * f_mm));

% --- 4. 计算在工作距离 D 时的物理视场大小 (mm) ---
% 基于相似三角形原理: FOV尺寸 / 工作距离 = 传感器尺寸 / 焦距
% => FOV尺寸 = (传感器尺寸 * 工作距离) / 焦距
H_x_mm = (sensor_width_mm * D_mm) / f_mm;
H_y_mm = (sensor_height_mm * D_mm) / f_mm;

% --- 5. 计算满足占比 p 的目标尺寸 (mm) ---
target_size_x_mm = H_x_mm * p;
target_size_y_mm = H_y_mm * p;

% --- 6. 将所有结果打包到结构体中返回 ---
results.fov_x_deg = fov_x_deg;
results.fov_y_deg = fov_y_deg;
results.H_x_mm = H_x_mm;
results.H_y_mm = H_y_mm;
results.target_size_x_mm = target_size_x_mm;
results.target_size_y_mm = target_size_y_mm;
results.sensor_width_mm = sensor_width_mm;
results.sensor_height_mm = sensor_height_mm;

end