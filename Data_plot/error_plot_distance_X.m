% 清除工作区和命令窗口
clear;
clc;

% 定义旋转角度真值
true_angles_row = 2:2:30; % 这是一个1x15的行向量
% true_angles_row = [true_angles_row, 40, 50, 60];
true_angles = true_angles_row'; % 将其转置为15x1的列向量，与estimated_angles兼容

% 从txt文件加载估计角度值
% 确保 estimated_angles.txt 文件在MATLAB当前工作目录中
% load函数如果文件是每行一个数字，会将其加载为15x1的列向量
estimated_angles = load('./data/tran_X.txt'); % 这是一个15x1的列向量
estimated_angles = estimated_angles(1:15);

% 检查真值和估计值数组的长度和维度是否匹配
if ~isequal(size(true_angles), size(estimated_angles))
    error('真值和估计角度数组的维度不匹配。请检查数据加载和转置。');
end

% 计算角度误差：估计值 - 真值 (现在维度匹配，可以进行逐元素减法)
angle_errors = estimated_angles - true_angles; % 结果将是15x1的列向量


% 计算测量标准差
% std函数默认除以 N-1 (无偏估计)，这通常是工程和科学中计算样本标准差的首选。
% 如果需要除以 N (总体标准差)，可以使用 std(angle_errors, 1)。
measurement_std_dev = std(angle_errors);
% 在命令窗口显示标准差
fprintf('测量误差的标准差 (Std Dev): %.4f °\n', measurement_std_dev);

% 绘制误差图
figure; % 创建一个新的图窗
plot(true_angles_row, angle_errors, '-o', 'LineWidth', 1.5, 'MarkerSize', 6, 'MarkerFaceColor', [0 0.4470 0.7410]); % 注意这里横轴依然使用原始的行向量true_angles_row，因为这更符合X轴的表示习惯

% 添加标题和轴标签 (使用中文)
title('平移（沿X轴）测量误差', 'FontSize', 14, 'FontWeight', 'bold');
xlabel('平移量真值 (mm)', 'FontSize', 12);
ylabel('平移量误差 (mm)', 'FontSize', 12);

% 添加网格
grid on;

% 调整y轴范围，使其包含所有误差值，并留有一定边距
% 确保y轴的零点在图中可见
y_min_val = min(angle_errors);
y_max_val = max(angle_errors);

if y_min_val == y_max_val
    y_range_buffer = 0.1; % 默认缓冲区
    y_min_plot = y_min_val - y_range_buffer;
    y_max_plot = y_max_val + y_range_buffer;
else
    y_range_buffer = (y_max_val - y_min_val) * 0.2; % 增加20%的边距
    y_min_plot = min(0, y_min_val - y_range_buffer); % 确保0在范围内
    y_max_plot = max(0, y_max_val + y_range_buffer); % 确保0在范围内
end
ylim([y_min_plot, y_max_plot]);

% 添加一条零误差线作为参考 (红色虚线)
hold on;
plot(true_angles_row, zeros(size(true_angles_row)), 'r--', 'LineWidth', 1); % 零误差线，与横轴维度匹配
legend('平移误差', '零误差线', 'Location', 'best', 'FontSize', 10);
hold off;

% 在图表的右上角标注测量标准差
std_dev_text = sprintf('标准差: %.4fmm', measurement_std_dev);
annotation('textbox', [0.71, 0.95, 0.2, 0.05], 'String', std_dev_text, ...
           'FitBoxToText', 'on', 'BackgroundColor', 'w', 'Color', 'k', ...
           'FontSize', 10, 'EdgeColor', 'none', 'HorizontalAlignment', 'right');
% 这里的 [0.7, 0.85, 0.2, 0.05] 是 [x, y, width, height]
% x=0.7 意味着从图的70%宽度开始，y=0.85意味着从图的85%高度开始
% width和height是文本框的相对大小，'FitBoxToText' 'on' 会自动调整大小


% 改进图的显示效果
set(gca, 'FontSize', 10); % 设置坐标轴刻度字体大小
box on; % 显示图边框

% 可以选择性地在每个数据点上显示误差值
for i = 1:length(true_angles_row)
    text(true_angles_row(i), angle_errors(i), sprintf('  %.4f', angle_errors(i)), ...
         'VerticalAlignment', 'bottom', 'HorizontalAlignment', 'left', 'FontSize', 8);
end

% 保存为PNG文件
saveas(gcf, './plot_result/Translation_X_Error_Plot.png'); 

% 保存为fig文件
saveas(gcf, './plot_result/Translation_X_Error_Plot.fig');

% 保存为PDF文件 (对于高质量的文档插入很有用)
% saveas(gcf, './plot_result/Translation_Z_Error_Plot.pdf');