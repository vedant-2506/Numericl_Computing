set terminal pngcairo size 800,600 enhanced font 'Helvetica,12'
set output 'Output/gaussian_nopivot_graph.png'
set title 'Gaussian Elimination WITHOUT Pivoting'
set xlabel 'Variable Index'
set ylabel 'Value'
set grid
plot 'Output/gaussian_nopivot_plot.dat' with linespoints lw 2 pt 7 title 'x'
