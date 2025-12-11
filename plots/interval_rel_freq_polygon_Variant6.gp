set terminal pngcairo enhanced font 'Arial,12'
set output 'plots/interval_rel_freq_polygon_Variant6.png'
set title 'Полігон ВІДНОСНИХ частот (Інтервальний ряд)'
set xlabel 'Середина інтервалу'
set ylabel 'Відносна частота (W)'
set grid
plot 'data/interval_rel_freq_Variant6.dat' using 1:2 with linespoints title 'Полігон'
