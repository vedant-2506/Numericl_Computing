set terminal pngcairo size 800,600 enhanced font 'Helvetica,12'
set output 'Output/crout_graph.png'
set title 'Crout LU - Solution'
set xlabel 'Variable Index'
set ylabel 'Value'
set grid
plot 'Output/crout_plot.dat' with linespoints lw 2 pt 7 title 'x'
