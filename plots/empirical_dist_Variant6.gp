set terminal pngcairo enhanced font 'Arial,12'
set output 'plots/empirical_dist_Variant6.png'
set title 'Емпірична функція розподілу F*(x)'
set xlabel 'X'
set ylabel 'F*(x)'
set yrange [0:1.05]
set grid
plot 'data/empirical_dist_Variant6.dat' using 1:2 with steps title 'F*(x)'
