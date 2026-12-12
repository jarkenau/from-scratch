#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1024
#define M 2028

double now(){
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec + t.tv_nsec * 1e-9;
}

void rand_arr(int width, int height, float arr[width][height], int max){
    for(int i = 0; i < width; i++){
        for(int j = 0; j < height; j++){
            arr[i][j] = random() % max;
        }
    }
}

/* TODO: try to get closer toM numpy, currently ~1.7 GFLOP/s haha */
void matmul(const float A[N][M], const float B[M][N], float C[N][N]){
  for(int i = 0; i < N; i++){
    for(int j = 0; j < N; j++){
      C[i][j] = 0;
      for(int k = 0; k < M; k++){
         C[i][j] += A[i][k] * B[k][j];
      }
    }
  } 
}

int main(void) {

  srandom(time(NULL));

  static float A[N][M], B[M][N], C[N][N];
  rand_arr(N, M, A, 100);
  rand_arr(M, N, B, 100);
  
  volatile float sink;
  for(int i = 0; i < 30; i++){
    
    double t0 = now();
    matmul(A, B, C);
    /* stop compiler from removing the loop */
    sink =  C[i % N][i % M];
    double t1 = now();

    printf("%.2f GFLOP/s\n", 2.0 * N*N*M / (t1 - t0) / 1e9);
  }
}
