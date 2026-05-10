#include <stdio.h>
#include <gmp.h>
#include <time.h>

int main() {
    mpz_t fact;
    mpz_init(fact);
    mpz_set_ui(fact, 1);
    
    int limit = 100000;
    
    clock_t start_time = clock();
    
    // Sequential calculation
    for (int i = 1; i <= limit; i++) {
        mpz_mul_ui(fact, fact, i);
    }
    
    clock_t end_time = clock();
    double total_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    
    printf("\n========================================\n");
    printf("SEQUENTIAL VERSION\n");
    printf("========================================\n");
    printf("%d! has %zu digits\n", limit, mpz_sizeinbase(fact, 10));
    printf("Total time: %.4f seconds\n", total_time);
    printf("========================================\n");
    
    mpz_clear(fact);
    return 0;
}