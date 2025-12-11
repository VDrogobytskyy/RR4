set terminal pngcairo enhanced font 'Arial,12'
set output 'plots/discrete_freq_polygon_Variant6.png'
set title 'Полігон ЧАСТОТ (Дискретний ряд)'
set xlabel 'Значення (X)'
set ylabel 'Частота (N)'
set grid
set yrange [0:*]
plot 'data/discrete_freq_Variant6.dat' using 1:2 with linespoints title 'N_i', 0
