/*
 * statistics.c
 * Procedural implementation (C) of mean, median, and mode
 * calculations over a list of integers.
 *
 * MSCS-632-M30 - Assignment 7: Multi-Paradigm Problem Solving
 *
 * Design notes (procedural paradigm):
 *  - All state lives in a plain int array allocated on the heap.
 *  - Behavior is expressed as free functions that operate on that
 *    array and its length; there is no bundling of data + behavior.
 *  - Memory is managed manually: every malloc has a matching free.
 */

#include <stdio.h>
#include <stdlib.h>

/* ---- function prototypes ---- */
void   sort_ints(int *arr, int n);
double calculate_mean(const int *arr, int n);
double calculate_median(const int *arr, int n); /* arr must already be sorted */
int   *calculate_mode(const int *arr, int n, int *mode_count, int *out_len);
void   print_array(const int *arr, int n);

int main(void) {
    /* Sample dataset (deliberately includes a multi-modal case) */
    int data[] = {4, 8, 6, 5, 3, 8, 9, 2, 8, 5, 5, 7};
    int n = (int)(sizeof(data) / sizeof(data[0]));

    /* Work on a heap copy so we can sort without disturbing the
       "original" input and to demonstrate manual memory management. */
    int *sorted = malloc((size_t)n * sizeof(int));
    if (sorted == NULL) {
        fprintf(stderr, "Error: memory allocation failed\n");
        return EXIT_FAILURE;
    }
    for (int i = 0; i < n; i++) {
        sorted[i] = data[i];
    }
    sort_ints(sorted, n);

    printf("Dataset : ");
    print_array(data, n);

    printf("Sorted  : ");
    print_array(sorted, n);

    double mean = calculate_mean(sorted, n);
    double median = calculate_median(sorted, n);

    int mode_count = 0;
    int mode_len = 0;
    int *modes = calculate_mode(sorted, n, &mode_count, &mode_len);
    if (modes == NULL) {
        fprintf(stderr, "Error: memory allocation failed\n");
        free(sorted);
        return EXIT_FAILURE;
    }

    printf("\n--- Statistics ---\n");
    printf("Mean    : %.4f\n", mean);
    printf("Median  : %.4f\n", median);
    printf("Mode    : ");
    print_array(modes, mode_len);
    printf("(occurs %d time(s))\n", mode_count);

    /* Manual cleanup - C has no garbage collector */
    free(sorted);
    free(modes);

    return EXIT_SUCCESS;
}

/* Simple ascending insertion sort - fine for small/medium arrays and
   keeps the procedural example self-contained (no library sort call
   needed to make the "procedural, manual logic" intent obvious). */
void sort_ints(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

double calculate_mean(const int *arr, int n) {
    if (n == 0) return 0.0;
    long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return (double)sum / (double)n;
}

/* Assumes arr is already sorted ascending */
double calculate_median(const int *arr, int n) {
    if (n == 0) return 0.0;
    if (n % 2 == 1) {
        return (double)arr[n / 2];
    }
    int lower = arr[n / 2 - 1];
    int upper = arr[n / 2];
    return (lower + upper) / 2.0;
}

/*
 * Returns a heap-allocated array containing every value that occurs
 * mode_count times (the maximum frequency). Caller must free() the
 * returned pointer. out_len receives the number of modes found.
 */
int *calculate_mode(const int *arr, int n, int *mode_count, int *out_len) {
    if (n == 0) {
        *mode_count = 0;
        *out_len = 0;
        return calloc(1, sizeof(int)); /* non-NULL empty allocation */
    }

    /* arr is sorted, so equal values are contiguous. Two passes:
       (1) find the max run length, (2) collect every value whose
       run length equals that max. */
    int best = 1;
    int run = 1;
    for (int i = 1; i < n; i++) {
        if (arr[i] == arr[i - 1]) {
            run++;
        } else {
            if (run > best) best = run;
            run = 1;
        }
    }
    if (run > best) best = run;

    /* Worst case every element is its own mode of length 1 */
    int *modes = malloc((size_t)n * sizeof(int));
    if (modes == NULL) return NULL;

    int count = 0;
    run = 1;
    for (int i = 1; i <= n; i++) {
        int boundary = (i == n) || (arr[i] != arr[i - 1]);
        if (!boundary) {
            run++;
            continue;
        }
        if (run == best) {
            modes[count++] = arr[i - 1];
        }
        run = 1;
    }

    *mode_count = best;
    *out_len = count;
    return modes;
}

void print_array(const int *arr, int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d%s", arr[i], (i < n - 1) ? ", " : "");
    }
    printf("]\n");
}
