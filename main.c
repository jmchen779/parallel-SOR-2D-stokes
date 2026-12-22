#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

double compute_u_residual(double* u, int N, int i);
double compute_v_residual(double* v, int N, int i);
double compute_P_residual(double* P, int N, int i);
double compute_u_upper_boundary_residual(double* u, int N, int i);
double compute_u_lower_boundary_residual(double* u, int N, int i);
double compute_u_left_boundary_residual(double* u, int N, int i);
double compute_u_right_boundary_residual(double* u, int N, int i);
double compute_v_left_boundary_residual(double* v, int N, int i);
double compute_v_right_boundary_residual(double* v, int N, int i);
double compute_P_left_boundary_residual(double* p, int N, int i);
double compute_P_upper_boundary_residual(double* p, int N, int i);
double compute_P_lower_boundary_residual(double* p, int N, int i);

//a program that uses SOR to numerically solvethe stokes flow equations, which describe a fluid which is highly
//viscous or slowly moving. The program takes command line arguments of N (grid size), k (number of threads)
// viscosity, pressure drop, relaxation parameter, tolerance, and max iterations. The outputs will be stored in 3
//txt files, 
int main(int argc, char *argv[]){
    //read in command line arguments
    int argi = 0;
    //print error if we dont have enough parameters
    if (argc < 9){
        printf("Error: Not enough arguments supplied\n");
        return 1;
    }
    int N = atoi(argv[++argi]);     printf("N = %d\n", N);            
    int k = atoi(argv[++argi]);     printf("Number of Threads: %d\n", k);
    double viscosity = atof(argv[++argi]);     printf("Viscosity: %.6lf\n", viscosity);
    double P = atof(argv[++argi]);     printf("P: %.6lf\n", P);
    double w = atof(argv[++argi]);     printf("Relaxation Patramater: %.6lf\n", w);
    double tol = atof(argv[++argi]);     printf("Error tolerance: %.6lf\n", tol);
    int num_iterations = atoi(argv[++argi]);     printf("Number of iterations = %d\n", num_iterations);    
    //think these need to be flipped
    // x velocity is of the shape N x N -1, (N rows, N-1 Columns)
    double *u = (double *)calloc(N*(N-1), sizeof(double));
    //y velocity is of the shape N-1 x N , (N-1 rows, N Columns)
    double *v = (double *)calloc(N*(N-1), sizeof(double));
    //pressure is of the shape N-1xN-1
    double *p = (double *)calloc((N-1)*(N-1), sizeof(double));
    double delta_x =  1.0 / (N-1);
    double residual_u = 100.0;
    double residual_v = 100.0;
    double residual_P = 100.0;
    double residual_u_black = 100.0;
    double residual_v_black = 100.0;
    double residual_P_black = 100.0;
    int l = 0;
    //main loop
    #pragma omp parallel num_threads(k) shared(N, w, tol, num_iterations, viscosity, P, u, v, p, l)
    {
    while((l < num_iterations) || (residual_u > tol && residual_v > tol && residual_P > tol)){
        //red cells residual calculation, also updates cells
        residual_u = compute_u_residual(u, N, 0);
        residual_v = compute_v_residual(v, N, 0);
        residual_P = compute_P_residual(p, N, 0);
        //black cell residual calculation, also updates cells
        residual_u_black = compute_u_residual(u, N, 1);
        residual_v_black = compute_v_residual(v, N, 1);
        residual_P_black = compute_P_residual(p, N, 1);
        //maybe remove these, and update in the compute residuals methods
        #pragma omp single
        {
        if (residual_u_black > residual_u){
            residual_u = residual_u_black;
        }
        if (residual_v_black > residual_v){
            residual_v = residual_v_black;
        }
        if (residual_P_black > residual_P){
            residual_P = residual_P_black;
        }
        l++;}
    }}
    //free arrays
    free(u);
    free(v);
    free(p);

    return 0;
}