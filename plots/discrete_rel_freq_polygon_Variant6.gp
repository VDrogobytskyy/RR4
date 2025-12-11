set terminal pngcairo enhanced font 'Arial,12'
set output 'plots/discrete_rel_freq_polygon_Variant6.png'
set title 'Полігон ВІДНОСНИХ частот (Дискретний ряд)'
set xlabel 'Значення (X)'
set ylabel 'Відносна частота (W)'
set grid
set yrange [0:*]
plot 'data/discrete_rel_freq_Variant6.dat' using 1:2 with linespoints title 'W_i', 0
