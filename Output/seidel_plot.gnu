set terminal pngcairo size 800,600 enhanced font 'Helvetica,12'
set output 'Output/seidel_graph.png'
set title 'Gauss-Seidel - Solution Vector'
set xlabel 'Variable Index'
set ylabel 'Value'
set grid
plot 'Output/seidel_plot.dat' with linespoints lw 2 pt 7 title 'x'
