set terminal pngcairo size 800,600 enhanced font 'Helvetica,12'
set output 'Output/doolittle_graph.png'
set title 'Doolittle LU - Solution'
set xlabel 'Variable Index'
set ylabel 'Value'
set grid
plot 'Output/doolittle_plot.dat' with linespoints lw 2 pt 7 title 'x'
