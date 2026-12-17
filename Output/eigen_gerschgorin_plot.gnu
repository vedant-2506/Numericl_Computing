set terminal png size 900,600
set output 'Output/eigen_gerschgorin_graph.png'
set title 'Gerschgorin Discs — Eigenvalue Bounds'
set xlabel 'Row Index'
set ylabel 'Value'
set grid
plot 'Output/eigen_gerschgorin_plot.dat' using 1:2 with linespoints lw 2 pt 7 title 'Centre', \
     'Output/eigen_gerschgorin_plot.dat' using 1:4 with linespoints lw 1 pt 5 dt 2 title 'Lower Bound', \
     'Output/eigen_gerschgorin_plot.dat' using 1:5 with linespoints lw 1 pt 5 dt 3 title 'Upper Bound'
