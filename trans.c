/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int tmp[8], i, j, row, k;

    if(M == 64 && N == 64){
        for(i = 0; i < N; i += 8){
            for(j = 0; j < M; j += 8){
                for(row = i; row < i + 4; row++){
                    for(k = 0;k < 8; k++){
                        tmp[k] = A[row][j + k];
                    }

                    for(k = 0;k < 4; k++){
                        B[j + k][row] = tmp[k];
                        B[j + k][row + 4] = tmp[k + 4];
                    }
                }

                for (int col = j; col < j + 4; ++col) {
                    for (k = 0; k < 4; ++k) {
                        tmp[k] = A[i + 4 + k][col];
                        tmp[4 + k] = B[col][i + 4 + k];
                    }
                    for (k = 0; k < 4; ++k)
                        B[col][i + 4 + k] = tmp[k];
                    for (k = 0; k < 4; ++k)
                        B[col + 4][i + k] = tmp[4 + k];
                }

                for (row = i + 4; row < i + 8; ++row) {
                    for (k = 0; k < 4; ++k)
                        tmp[k] = A[row][j + 4 + k];
                    for (k = 0; k < 4; ++k)
                        B[j + 4 + k][row] = tmp[k];
                }
            }
        }

        return;
    }

    for(i = 0; i < N; i += 8){
        for(j = 0;j < M;j += 8){
            for(row = i;row < i + 8 && row < N; row++){
                for(k = 0;k < 8 && j + k < M; k++){
                    tmp[k] = A[row][j + k];
                }

                for(k = 0;k < 8 && j + k < M; k++){
                    B[j + k][row] = tmp[k];
                }
            }
        }
    }
}  

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

