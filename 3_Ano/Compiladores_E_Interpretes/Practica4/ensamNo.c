#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100000
#define ITER 10000

int main(){

    int i, j, k;
    float *x = (float *)malloc((2 * N) * (2 * N) * sizeof(float));
    float *z = (float *)malloc((2 * N) * (2 * N) * sizeof(float));
    
    
    //Sin optimizar
    for(k = 0; k < ITER; k++) {
        for(j = -N; j < N; j++) {
            for(i = -N; i < N; i++) {
                if(i != 0 && j != 0)
                    z[N+j * (2 * N) + N+i] = x[N+j * (2 * N) + N+i] / (i * j);
                else
                    z[N+j * (2 * N) + N+i] = x[N+j * (2 * N) + N+i] * 2;
            }
        }
    }
}