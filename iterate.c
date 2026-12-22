#include <stdio.h>
#include <stdbool.h>
#include "SOR.h"
#include <stdlib.h>
#include <omp.h>
#include <math.h>
//compute the residual of the x velocity and update accordingly 
//u is a pointer to the array you want to update, N is the number of grid points, and i is 0 for red cells and 1 for black cells
double compite_u_residual(double *u, int N, bool red){
    int z = 0;
    if (red){
        int z = 1;
    }
    int i, j;
    #pragma omp for shared(z) private(i, j) schedule(static, 1)
    for (i = 0 ; i < N-1; i++){
        for (j = (i + z)%2; j < N; j+=2){
            //TODO: add sor logic in here
        }
    }
}