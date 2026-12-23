#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#define P 10

struct timeval inicio, final;
double tiempo;

int main() {

    int Na[10] =    {100,250,500,1000,2500,5000,7500,10000,15000,20000};
    int ITERa[10] = {10000,5000,2000,1000,500,200,100,50,20,10};

    srand(time(NULL));

    //Bucle externo P veces
    for(int p = 0; p < P; p++) {

        int N = Na[p];
        int ITER = ITERa[p];

        char nombreArchivo[50];

        //Crear nombre: 1Opt.txt, 2Opt.txt, ...
        sprintf(nombreArchivo, "OptPruebas/%dOpt.txt", p+1);

        //Abrir archivo
        FILE *f = fopen(nombreArchivo, "w");

        if(f == NULL) {
            printf("Error abriendo archivo %s\n", nombreArchivo);
            return 1;
        }

        //Repeticiones temporales
        for(int w = 0; w < 20; w++) {

            //Reservar memoria dinámica
            float *x = (float *)malloc((2 * N) * (2 * N) * sizeof(float));
            float *z = (float *)malloc((2 * N) * (2 * N) * sizeof(float));

            if(x == NULL || z == NULL) {
                printf("Error reservando memoria\n");
                fclose(f);
                return 1;
            }

            //Inicializar matrices
            for(int j = 0; j < 2 * N; j++) {
                for(int i = 0; i < 2 * N; i++) {

                    x[j * (2 * N) + i] =
                        ((float)rand() / RAND_MAX) * 100.0f;

                    z[j * (2 * N) + i] = 0.0f;
                }
            }

            //Comenzar medición
            gettimeofday(&inicio, NULL);

            int i, j, k;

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

            //Finalizar medición
            gettimeofday(&final, NULL);

            tiempo = (
                (final.tv_sec - inicio.tv_sec) +
                ((final.tv_usec - inicio.tv_usec) / 1.e6)
                ) / (double)ITER;

            //Convertir punto decimal en coma decimal
            char buffer[50];
            sprintf(buffer, "%.9f", tiempo);

            for(int c = 0; buffer[c] != '\0'; c++) {
                if(buffer[c] == '.')
                    buffer[c] = ',';
            }

            //Guardar tiempo en archivo
            fprintf(f, "%s\n", buffer);
            printf("%s\n", buffer);

            //Liberar memoria
            free(x);
            free(z);
        }

        //Cerrar archivo
        printf("Iteracion %d completada\n", p+1);
        fclose(f);
    }

    return 0;
}