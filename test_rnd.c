/*
* enee140_test_rnd.c
*
* Test 1000 randomly generated numbers for uniformity,
* using a chi‐squared test with 10 bins.
*/

#include <stdio.h>
#include <stdlib.h>

int main() {
    int n; // expected number of integers
    int count = 0; // number of integers read
    int num; // current integer being read
    int i;

    // initialize 10 bins, each with expected probability of 1/10
    int bins[10] = {0};

    // Get the expected count
    scanf("%d", &n);


    // Read each number and place into the appropriate bin
    while (count<n) {
        if (scanf("%d", &num) != 1) {
            // Edge Case, fewer numbers than provided
            printf("%d numbers are required, but only %d were provided.\n", n, count);
            return 0;
        }
        // Check if it's in the range
        if (num<0 || num > 99) {
            printf("%d is not in the [0, 99] range.\n", num);
            return 0;
        }
        // Place into bins
        bins[num/10]++;
        count++;
    }

    // Compute chi-squared statistic
    float expected = (float)n / 10.0;
    float D = 0.0;

    for (i=0; i<10; i++) {
        float diff = (float)bins[i] - expected;
        D += (diff * diff)/expected;
    }

    //Print final conclusion based on the value of D
    /*
     * If D<=16.648 -> sequence is consistent with the exponential distribution
     * If D<=21.666 -> sequence is suspicious
     * If none of the following cases -> sequence is unlikely to come from an exponential distribution
     */
    if (D<=14.684) {
        printf("The sequence is consistent with the uniform distribution (D = %.2f).\n", D);
    }
    else if (D<=21.666) {
        printf("The sequence is suspicious (D = %.2f).\n", D);
    }
    else {
        printf("The sequence is unlikely to come from a uniform distribution (D = %.2f).\n", D);
    }

    return 0;
}






