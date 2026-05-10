#include <stdio.h>
#include <mpi.h>
#include <gmp.h>
#include <string.h>
#include <stdlib.h>
int main(int argc, char *argv[]) {
   int rank, size;
   double start_time, end_time, total_time;
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    mpz_t fact;
    mpz_init(fact);
    mpz_set_ui(fact,1);
    int limit=100000;
    int range_size=limit/size;
    MPI_Barrier(MPI_COMM_WORLD);//all processors start 
    start_time = MPI_Wtime();
    //
    if(rank==0)
    {
        int start = (rank) * range_size + 1;
        int end = (rank == size - 1) ? limit : (rank+1) * range_size;
        for (int i = start; i <=end; i++)
        {
            mpz_mul_ui(fact,fact,i);
        }
        mpz_t temp;
        mpz_init(temp);
        MPI_Status  status;
        int len;
        for (int i = 1; i < size; i++)
        {
        MPI_Irecv(&len,1,MPI_INT,i,0,MPI_COMM_WORLD,&status);
            char *str = malloc(len);
        MPI_Irecv(str,len,MPI_CHAR,i,1,MPI_COMM_WORLD,&status);
        printf("fuck");
        mpz_set_str(temp,str,10);
        mpz_mul(fact,fact,temp);
        free(str);
        }
        mpz_clear(temp);
        end_time = MPI_Wtime();
        total_time = end_time - start_time;
        printf("\n========================================\n");
        printf("PARALLEL MPI VERSION\n");
        printf("========================================\n");
        printf("Processes used: %d\n", size);
        printf("%d! has %zu digits\n", limit, mpz_sizeinbase(fact, 10));
        printf("Total time: %.4f seconds\n", total_time);
        printf("========================================\n");
    }
    else
    {
        int start = (rank) * range_size + 1;
        int end = (rank == size - 1) ? limit : (rank+1) * range_size;
        for (int i = start; i <=end; i++)
        {
            mpz_mul_ui(fact,fact,i);
        }
        char *str = mpz_get_str(NULL, 10, fact);
        int len=strlen(str)+1;
        //MPI_Send(&len, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
        //MPI_Send(str,len,MPI_CHAR,0,1,MPI_COMM_WORLD);
        free(str);
        mpz_clear(fact);
    }
    MPI_Finalize();

    return 0;
}