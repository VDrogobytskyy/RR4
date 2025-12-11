set terminal pngcairo enhanced font 'Arial,12'
set output 'plots/interval_freq_polygon_Variant6.png'
set title 'Полігон частот (Інтервальний ряд)'
set xlabel 'Середина інтервалу'
set ylabel 'Частота (N)'
set grid
plot 'data/interval_freq_Variant6.dat' using 1:2 with linespoints title 'Полігон'
