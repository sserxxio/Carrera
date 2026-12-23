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
    
    
    //Código optimizado
            for(k = 0; k < ITER; k++) {

                //j < 0
                for(j = -N; j < 0; j++) {

                    //i < 0
                    for(i = -N; i < 0; i++)
                        z[(N+j) * (2*N) + (N+i)] =
                            x[(N+j) * (2*N) + (N+i)] / (i * j);

                    //i > 0
                    for(i = 1; i < N; i++)
                        z[(N+j) * (2*N) + (N+i)] =
                            x[(N+j) * (2*N) + (N+i)] / (i * j);
                }

                //j > 0
                for(j = 1; j < N; j++) {

                    //i < 0
                    for(i = -N; i < 0; i++)
                        z[(N+j) * (2*N) + (N+i)] =
                            x[(N+j) * (2*N) + (N+i)] / (i * j);

                    //i > 0
                    for(i = 1; i < N; i++)
                        z[(N+j) * (2*N) + (N+i)] =
                            x[(N+j) * (2*N) + (N+i)] / (i * j);
                }

                //j == 0
                for(i = -N; i < N; i++)
                    z[N * (2*N) + (N+i)] =
                        x[N * (2*N) + (N+i)] * 2;

                //i == 0, j < 0
                for(j = -N; j < 0; j++)
                    z[(N+j) * (2*N) + N] =
                        x[(N+j) * (2*N) + N] * 2;

                //i == 0, j > 0
                for(j = 1; j < N; j++)
                    z[(N+j) * (2*N) + N] =
                        x[(N+j) * (2*N) + N] * 2;
            }
}