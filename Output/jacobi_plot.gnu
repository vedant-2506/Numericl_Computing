set terminal pngcairo size 800,600 enhanced font 'Helvetica,12'
set output 'Output/jacobi_graph.png'
set title 'Gauss-Jacobi - Solution Vector'
set xlabel 'Variable Index'
set ylabel 'Value'
set grid
plot 'Output/jacobi_plot.dat' with linespoints lw 2 pt 7 title 'x'
