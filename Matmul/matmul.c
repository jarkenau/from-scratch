#include <stdio.h>

#define N 2
#define M 3
#define K 2

/* TODO: add GLFOP/s counting */

void matmul(const int A[N][M], const int B[M][K], int C[N][K]){
  for(int i = 0; i < N; i++){
    for(int j = 0; j < K; j++){
      C[i][j] = 0;
      for(int k = 0; k < M; k++){
         C[i][j] += A[i][k] * B[k][j];
      }
    }
  } 
}

int main(void) {
  
  int A[N][M] = { {1, 2, 3}, {4, 5, 6} };
  int B[M][K] = { {1, 0}, {0, 1}, {1, 1} };
  int C[N][K];                 

  matmul(A, B, C);

  for (int i = 0; i < N; i++){
    printf("%d %d\n", C[i][0], C[i][1]);
  }
}
