# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
#include <time.h>

int main(){ 
    srand(time(NULL));
    int n = 11; // number of points
    int steps = 201; // time 
    double Tmax = 100.0;
    double alpha = 0.04; // diffusion coefficient
    double dx = 1.0; // space step, double as can be fractions, take dx = dy
    double dt = 0.1; // time step

    double* data = malloc(n*n*sizeof(double)); // current temp
    double* data_new = malloc(n*n*sizeof(double)); // new temp

    // create array of pointers
    double **u = malloc(n * sizeof(double*));
    double **u_new = malloc(n * sizeof(double*));

    for (int i = 0; i < n; i++) {
        u[i] = &data[i * n];
        u_new[i] = &data_new[i * n];
    }
    // initial condition; random set up
    for(int i=0; i<n; i++){
        for (int j=0; j<n; j++){
            u[i][j] = 1.0 + (rand() / (double)RAND_MAX) * Tmax; // random temp between 0 and 1000
        }
    }


    // gnuplot stuff

    FILE* gp = popen("gnuplot -persistent", "w");

    fprintf(gp, "set terminal qt size 800,500\n");   // qt terminal for live view
    fprintf(gp, "set xrange [0:%d]\n", n-1);
    fprintf(gp, "set yrange [0:%d]\n", n-1);

    //fprintf(gp, "unset ytics\n");
    fprintf(gp, "set xtics 0.5,1,%f\n", n-0.5);  
    fprintf(gp, "set ytics 0.5,1,%f\n", n-0.5);
      

    fprintf(gp, "unset key\n");

    fprintf(gp, "set label 1 at graph 0.85,1.15 front\n");
    fprintf(gp, "set label 1 font ',12'\n");   // optional, make text readable
    fprintf(gp, "set label 1 nopoint\n");      // no point marker
    fprintf(gp, "set label 1\n"); 

    fprintf(gp, "set palette defined (0 'blue', 50 'green', 100 'red')\n");
    fprintf(gp, "set cbrange [0:%f]\n", Tmax); 
    fprintf(gp, "set style fill solid 0.5 border lt -1\n");
    fprintf(gp, "set boxwidth 1 absolute\n");
    fprintf(gp, "set grid xtics ytics front lw 1 lc rgb 'black'\n");
    fprintf(gp, "set format x ''\n");  // no x-axis labels
    fprintf(gp, "set format y ''\n");  // no y-axis labels

    fprintf(gp, "set view map\n");
    fflush(gp);
    
    // update
    for (int t = 0; t < steps; t++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // wrapping for pbc
                int ip = (i + 1) % n;          
                int im = (i - 1 + n) % n;       
                int jp = (j + 1) % n;           
                int jm = (j - 1 + n) % n;      

                u_new[i][j] = u[i][j] + alpha * dt / (dx * dx) * (u[ip][j] + u[im][j] + u[i][jp] + u[i][jm] - 4.0 * u[i][j]);
            }
        }

        // swap pointers
        double** temp = u;
        u = u_new;
        u_new = temp;

        // write to file
        FILE* f = fopen("heatmap_2D.dat","w");
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                fprintf(f, "%d %d %f\n", i, j, u[i][j]);
            }
            fprintf(f, "\n");
        }
        fclose(f);

        fprintf(gp, "set title sprintf('Time: %d', %d)\n", t, t);
        fprintf(gp, "plot 'heatmap_2D.dat' using 1:2:3 with image lc palette\n");
        fflush(gp);

        if (t ==0) {
            sleep(1); 
        } else{
            usleep(100000); 
        }

    }
    free(u);
    free(u_new);
    pclose(gp);
    return 0;
}