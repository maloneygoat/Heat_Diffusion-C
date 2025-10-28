# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
#include <time.h>

int main(){
    srand(time(NULL));
    int n = 10; // number of points
    int steps = 101; // time 
    double Tmax = 100.0;
    double alpha = 0.04; // diffusion coefficient
    double dx = 1.0; // space step, double as can be fractions
    double dt = 0.1; // time step

    double* u = malloc(n*sizeof(double)); // current temp
    double* u_new = malloc(n*sizeof(double)); // new temp

    // initial condition; random set up
    for(int i=0; i<n; i++){
        u[i] = 1.0 + (rand() / (double)RAND_MAX) * Tmax; // random temp between 0 and 1000
    }

    // gnuplot stuff

    FILE* gp = popen("gnuplot -persistent", "w");

    fprintf(gp, "set terminal qt size 800,500\n");   // qt terminal for live view
    fprintf(gp, "set xrange [0:%d]\n", n-1);
    int ysteps = 5; // pseudo-2D height
    fprintf(gp, "set yrange [0:%d]\n", ysteps-1);
    fprintf(gp, "unset ytics\n");
    fprintf(gp, "unset key\n");

    fprintf(gp, "set label 1 at graph 0.85,1.15 front\n");
    fprintf(gp, "set label 1 font ',12'\n");   // optional, make text readable
    fprintf(gp, "set label 1 nopoint\n");      // no point marker
    fprintf(gp, "set label 1\n"); 

    fprintf(gp, "set palette defined (0 'blue', 50 'green', 100 'red')\n");
    fprintf(gp, "set cbrange [0:%f]\n", Tmax); 
    fprintf(gp, "set style fill solid 1.0 border lt -1\n");
    fprintf(gp, "set boxwidth 1 absolute\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "set view map\n");
    fflush(gp);
    
    // update
    for(int t=0; t<steps; t++){
        for(int i=1; i<n-1; i++){
            u_new[i] = u[i] + alpha * dt / (dx * dx) * (u[i+1] - 2*u[i] + u[i-1]);
        }
        // boundary conditions, periodic
        u_new[0] = u[0] + alpha * dt / (dx * dx) * (u[1] - 2*u[0] + u[n-1]);
        u_new[n-1] = u[n-1] + alpha * dt / (dx * dx) * (u[0] - 2*u[n-1] + u[n-2]);

        // swap pointers
        double* temp = u;
        u = u_new;
        u_new = temp;

        // write to file
        FILE* f = fopen("heatmap_1D.dat","w");
        for(int i=0;i<n;i++){
            for(int j=0;j<ysteps;j++){
                fprintf(f, "%d %d %f\n", i, j, u[i]);
            }
        }
        fclose(f);

        fprintf(gp, "set title sprintf('Time: %d', %d)\n", t, t);
        fprintf(gp, "plot 'heatmap_1D.dat' using 1:2:3 with boxes lc palette\n");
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