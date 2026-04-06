/*
* enee140_gen_rnd.c
*
* Generate random numbers, in different ranges and
* from various distributions.
*
*/

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>

/*
* Public API -- Function prototypes
*/

void seed_rnd (unsigned seed, int algorithm);
void get_rnd_max();
unsigned gen_rnd();
unsigned gen_rnd_limit(unsigned limit);
int gen_rnd_range(int min_gen, int max_gen);
float gen_rnd_float(float min_gen, float max_gen);
float gen_rnd_exp(float mean);

/*
* State variables of the RNG.
*/

unsigned X; // Current value of RNG
unsigned m; // Modulus exponent: M = 2^m
unsigned A; // Multiplier
unsigned B; // Increment


/* Read menu choices until limit reached (max_options)
 * Reprompts on invalid input up to 2 times
 * Terminates the program if user fails 3 times
*/
int get_menu_option(int max_option) {

    int choice;
    int attempts = 0;
    int limit = 3;

    while(attempts < limit) {

        printf("Enter your choice (1-%d): ", max_option);
        scanf("%d", &choice);

        if (choice >= 1 && choice <= max_option) {
            return choice;
        }

        attempts++;
        if (attempts<3) {
            printf("Sorry, that is not a valid option\n");
        }
    }

    printf("You have entered 3 invalid options. Goodbye!\n");
    exit(0);

}

int main() {

    int choice; // menu choice
    int alg; // algorithm choice: 1-3
    unsigned seed; // seed for the RNG
    int i;

    int length; // of random numbers to generate
    unsigned limit; // upper bound limit

    // Based on the menu option
    int min_int;
    int max_int;
    float min_float;
    float max_float;
    float mean;


    // Displayed message
    printf("Welcome to the ENEE140 pseudo-random number generator!\n");
    printf("1: Print RND_MAX\n");
    printf("2: Generate uniformly-distributed positive integers\n");
    printf("3: Generate uniformly-distributed positive integers, up to a given limit\n");
    printf("4: Generate uniformly-distributed integers, from a given range\n");
    printf("5: Generate uniformly-distributed floats, from a given range\n");
    printf("6: Generate exponentially-distributed floats\n");

    choice = get_menu_option(6);


    /* Not needed anymore
    if (choice == -1) {
        return 0;
    }
    */

    // Prompt the algorithm selection
    printf("Select the algorithm to use.\n");

    alg = get_menu_option(3);

    /* Not needed anymore
    if (alg == -1) {
        return 0;
    }
    */

    // Prompt the seed
    printf("Select the seed for the random number generator: ");
    scanf("%u", &seed);

    // Initialize the RNG
    seed_rnd(seed, alg);

    switch(choice) {

        case 1:
            // Display the RND_MAX for the algorithm
            get_rnd_max();
            break;

        case 2:
            // Generate uniformly-distributed positive integers
            printf("How many numbers should I generate: ");
            scanf("%d", &length);
            for (i=0; i<length; i++) {
                printf("%u ", gen_rnd());
            }
            printf("\n");
            break;

        case 3:
            // Generate uniformly-distributed positive integers until the given limit
            printf("How many numbers should I generate: ");
            scanf("%d", &length);
            printf("Enter the maximum number to generate: ");
            scanf("%u", &limit);
            for (i=0; i<length; i++) {
                printf("%u ", gen_rnd_limit(limit));
            }

            printf("\n");
            break;

        case 4:
            // Generate uniformly-distributed integers from a given range
            printf("How many numbers should I generate: ");
            scanf("%d", &length);

            printf("Enter the minimum number to generate: ");
            scanf("%d", &min_int);

            printf("Enter the maximum number to generate: ");
            scanf("%d", &max_int);

            for (i=0; i<length; i++) {
                printf("%d ", gen_rnd_range(min_int, max_int));
            }
            printf("\n");
            break;

        case 5:
            // Generate uniformly-distributed floats from a given range
            printf("How many numbers should I generate: ");
            scanf("%d", &length);

            printf("Enter the minimum number to generate: ");
            scanf("%f", &min_float);

            printf("Enter the maximum number to generate: ");
            scanf("%f", &max_float);

            for (i=0; i<length; i++) {
                printf("%.2f ", gen_rnd_float(min_float, max_float));
            }
            printf("\n");
            break;


        case 6:
            // Generate exponentially-distributed floats with a given mean
            printf("How many numbers should I generate: ");
            scanf("%d", &length);

            printf("Enter the mean of the distribution: ");
            scanf("%f", &mean);

            while (mean <= 0) {
                printf("Error: The mean must be a positive number.\n");
                printf("Enter the mean of the distribution: ");
                scanf("%f", &mean);
            }
            for (i=0; i<length; i++) {
                printf("%.2f ", gen_rnd_exp(mean));
            }

            printf("\n");
            break;
    }

    return 0;
}



// Empty function implementations for partial submission - 3/13/2026

// Initialize the global variables for RNG based on alg choice
// Sets the seed
void seed_rnd (unsigned seed, int algorithm) {
    if (algorithm == 1) {
        m = 32;
        A = 214013;
        B = 2531011;
    }
    else if (algorithm == 2) {
        m = 32;
        A = 1103515245;
        B = 12345;
    }
    else if (algorithm == 3) {
        m = 31;
        A = 1103515245;
        B = 12345;
    }
    X = seed;
}

// Prints RND_MAX for the selected algorithm
void get_rnd_max() {
    if (m ==32) {
        printf("%u\n", UINT_MAX);
    }
    else {
        printf("%u\n", (1u << m) - 1);
    }
}

// Generates the next random number using the LC Method
// X = (A*X+B)%M
unsigned gen_rnd() {
    X = A*X+B;
    if (m < 32) {
        X = X & ((1u <<m) - 1);
    }
    return X;
}

// Generates a random unsigned int from 0 to limit
unsigned gen_rnd_limit(unsigned limit) {
    unsigned rand_max;
    if (m == 32) {
        rand_max = UINT_MAX;
    }
    else {
        rand_max = (1u << m) - 1;
    }

    // If limit equals the rand_max return gen_rnd() directly to avoid overflow
    if (limit == rand_max) {
        return gen_rnd();
    }
    return gen_rnd() % (limit +1);
}


// Generate a random integers between min_gen and max_gen
int gen_rnd_range(int min_gen, int max_gen) {
    // Check special case when min_gen>max_gen
    if (min_gen > max_gen) {
        return 0;
    }
    return (int)gen_rnd_limit((unsigned)(max_gen - min_gen)) + min_gen;
}

// Generate a random float between min_gen and max_gen
float gen_rnd_float(float min_gen, float max_gen) {
    // Check special case when min_gen > max_gen
    if (min_gen > max_gen) {
        return 0;
    }
    float rand_max_plus1;
    if (m == 32) {
        rand_max_plus1 = (float)UINT_MAX + 1.0f;
    }
    else {
        rand_max_plus1 = (float)(1u <<m);
    }
    // Standardize so it is between 0.0 and 1.0
    float unit = (float)gen_rnd() / rand_max_plus1;
    return unit * (max_gen - min_gen) + min_gen;
}

// Generate a random float from an exponential distribution with given mean.
float gen_rnd_exp(float mean) {
    float u = gen_rnd_float(0.0, 1.0);
    if (u==0.0) {
        u = (float)1e-7;
    }
    return -mean*((float)log(u));
}
