set terminal pngcairo enhanced font 'Arial,12'
set output 'plots/interval_rel_freq_hist_Variant6.png'
set title 'Гістограма ВІДНОСНИХ частот (Інтервальний ряд)'
set xlabel 'Значення (X)'
set ylabel 'Відносна частота / Ширина інтервалу'
set style fill solid 1.0 border -1
set style data histograms
plot 'data/interval_rel_freq_Variant6.dat' using 1:2:3 with boxes fs solid 0.5 title 'W_i / h_i'
