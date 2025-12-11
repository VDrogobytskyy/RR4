set terminal pngcairo enhanced font 'Arial,12'
set output 'plots/interval_freq_hist_Variant6.png'
set title 'Гістограма ЧАСТОТ (Інтервальний ряд)'
set xlabel 'Значення (X)'
set ylabel 'Частота / Ширина інтервалу'
set style fill solid 1.0 border -1
set style data histograms
plot 'data/interval_freq_Variant6.dat' using 1:2:3 with boxes fs solid 0.5 title 'N_i / h_i'
