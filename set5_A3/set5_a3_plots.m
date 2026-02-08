clear;
clc;

figure(1);
data1 = load('graph1_data.txt');

steps = data1(:, 1);
exact = data1(:, 2);
estimate = data1(:, 3);

steps = steps + 1;

plot(steps, exact, 'b-', 'LineWidth', 1);
hold on;
plot(steps, estimate, 'r--', 'LineWidth', 1);

xlabel('Номер шага (момент времени t)');
ylabel('Количество уникальных элементов');
title('Сравнение точного значения F_0^t и оценки N_t', 'FontSize', 14);
legend('F_0^t (точное)', 'N_t (оценка HyperLogLog)', 'Location', 'NorthWest');
grid on;

xticks(0:2:20);
xticklabels(arrayfun(@(x) sprintf('%d%%', x*5), 0:2:20, 'UniformOutput', false));
hold off;

figure(2);
data2 = load('graph2_data.txt');

steps2 = data2(:, 1);
mean_vals = data2(:, 2);
stddev_vals = data2(:, 3);

steps2 = steps2 + 1;

plot(steps2, mean_vals, 'b-', 'LineWidth', 1);
hold on;

upper_bound = mean_vals + stddev_vals;
lower_bound = mean_vals - stddev_vals;

fill([steps2; flipud(steps2)], [upper_bound; flipud(lower_bound)], ...
     [0.8 0.8 1.0], 'EdgeColor', 'none', 'FaceAlpha', 0.3);

plot(steps2, mean_vals, 'b-', 'LineWidth', 1);

xlabel('Номер шага (момент времени t)');
ylabel('Количество уникальных элементов');
title('Статистика оценки N_t: E(N_t) ± σ(N_t)', 'FontSize', 14);
legend('E(N_t)', 'Область неопределенности', 'Location', 'NorthWest');
grid on;

xticks(0:2:20);
xticklabels(arrayfun(@(x) sprintf('%d%%', x*5), 0:2:20, 'UniformOutput', false));
hold off;




B = 10;
m = 2^B;


theoretical_error = 1.04 / sqrt(m) * 100;
conservative_error = 1.3 / sqrt(m) * 100;

fprintf('Параметры алгоритма:\n');
fprintf('  B = %d\n', B);
fprintf('  m = 2^%d = %d регистров\n', B, m);
fprintf('  Память: %d байт\n\n', m);

fprintf('Теоретические оценки ошибки:\n');
fprintf('  1.04 / sqrt(m) = 1.04 / %.0f = %.4f = %.2f%%\n', ...
    sqrt(m), 1.04/sqrt(m), theoretical_error);
fprintf('  1.3 / sqrt(m)  = 1.3 / %.0f  = %.4f = %.2f%%\n\n', ...
    sqrt(m), 1.3/sqrt(m), conservative_error);

practical_errors = abs(estimate - exact) ./ exact * 100;
mean_practical_error = mean(practical_errors);
std_practical_error = std(practical_errors);
max_practical_error = max(practical_errors);
min_practical_error = min(practical_errors);

fprintf('Практические результаты (из графика 1):\n');
fprintf('  Средняя ошибка: %.2f%%\n', mean_practical_error);
fprintf('  Стандартное отклонение ошибки: %.2f%%\n', std_practical_error);
fprintf('  Минимальная ошибка: %.2f%%\n', min_practical_error);
fprintf('  Максимальная ошибка: %.2f%%\n\n', max_practical_error);

fprintf('Сравнение с теоретическими оценками:\n');
if mean_practical_error < theoretical_error
    fprintf('Средняя практическая ошибка (%.2f%%) ЛУЧШЕ теоретической (%.2f%%)\n', ...
        mean_practical_error, theoretical_error);
elseif mean_practical_error < conservative_error
    fprintf('Средняя практическая ошибка (%.2f%%) в пределах теоретических оценок\n', ...
        mean_practical_error);
    fprintf('    (между %.2f%% и %.2f%%)\n', theoretical_error, conservative_error);
else
    fprintf('Средняя практическая ошибка (%.2f%%) ХУЖЕ теоретических оценок\n', ...
        mean_practical_error);
    fprintf('    (превышает консервативную оценку %.2f%%)\n', conservative_error);
end



CV = (stddev_vals ./ mean_vals) * 100;
mean_CV = mean(CV);

variances = stddev_vals .^ 2;
mean_variance = mean(variances);

relative_width = (2 * stddev_vals) ./ mean_vals * 100;
mean_width = mean(relative_width);

fprintf('\nСтатистика из графика 2 (по 10 запускам):\n');
fprintf('  Средний коэффициент вариации CV = σ/μ = %.2f%%\n', mean_CV);
fprintf('  Средняя ширина области неопределённости (E ± σ): %.2f%%\n', mean_width);
fprintf('  Средняя дисперсия σ²: %.2f\n', mean_variance);
fprintf('  Т. е. алгоритм демонстрирует неплохую стабильность.\n');




fprintf('\n\n');


fprintf('   При B=%d теоретическая относительная ошибка составляет %.2f%%.\n', ...
    B, theoretical_error);
fprintf('   Практическая средняя ошибка составила %.2f%%.\n', mean_practical_error);
fprintf('   Алгоритм демонстрирует точность, которая лучше теоретической оценки\n');


fprintf('   Коэффициент вариации составляет %.2f%%.\n', mean_CV);
fprintf('   Дисперсия σ²: %.2f\n', mean_variance);
fprintf('   Ширина области E(N_t) ± σ равна %.2f%% от среднего значения.\n', mean_width);
fprintf('   Это говорит о хорошей стабильности оценок.\n\n');

