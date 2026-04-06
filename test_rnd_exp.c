/*
 * enee140_test_rnd_exp.c
 *
 */

#include <stdio.h>
#include <math.h>


int main() {
    int n; // expected number of integers
    int count = 0; // number of integers read
    float num; // current integer being read
    int i;


    //Compute the bin edges so each pin has expected probability of 1/10
    // **Last bin has no upper edge (can go till infinity)
    float edges[9];
    for (i=0; i<9; i++) {
        edges[i] = -log(1.0 - (i+1)*0.1);
    }

    // initialize 10 bins, each with expected probability of 1/10
    int bins[10] = {0};

    // Get the expected count of the first line
    scanf("%d", &n);

    // Read each number and place into the current bin
    while (count<n) {
        if (scanf("%f", &num) != 1) {
            // Edge case if not fewer numbers provided than expected
            printf("%d numbers are required, but only %d were provided.\n", n, count);
            return 0;
        }

        // Edge case when number is negative
        if (num<0) {
            printf("%f is not a valid exponential number (must be positive).\n", num);
            return 0;
        }

        // Find which bin the number falls ino by comparing with each edge
        int bin = 9; // default is last bin when greater than all edges
        for (i=0; i<9; i++) {
            if (num<edges[i]) {
                bin = i;
                break;
            }
        }
        bins[bin]++;
        count++;
    }

    // Compute Chi-Squared Statistic
    float expected = (float)n / 10.0; // Each bin has equal expected probability
    float D = 0.0;

    for (i=0; i<10; i++) {
        float diff = (float)bins[i] - expected;
        D+=(diff*diff)/expected;
    }

    //Print conclusion based on the value of D
    /*
     * If D<=16.648 -> sequence is consistent with the exponential distribution
     * If D<=21.666 -> sequence is suspicious
     * If none of the following cases -> sequence is unlikely to come from an exponential distribution
     */

    if (D<=14.684) {
        printf("The sequence is consistent with the exponential distribution (D = %.2f).\n", D);
    }
    else if (D<=21.666) {
        printf("The sequence is suspicious (D = %.2f).\n", D);
    }
    else {
        printf("The sequence is unlikely to come from an exponential distribution (D = %.2f).\n", D);
    }

    return 0;
}
