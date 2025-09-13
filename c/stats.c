#include <stdio.h>
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int ia = *(const int*)a, ib = *(const int*)b;
    return (ia > ib) - (ia < ib);
}

double mean(const int *a, int n) {
    long long sum = 0;
    for (int i = 0; i < n; ++i) sum += a[i];
    return (n == 0) ? 0.0 : (double)sum / (double)n;
}

double median(const int *sorted, int n) {
    if (n == 0) return 0.0;
    if (n % 2) return (double)sorted[n/2];
    return (sorted[n/2 - 1] + sorted[n/2]) / 2.0;
}

void print_modes(const int *sorted, int n) {
    if (n == 0) { printf("[]"); return; }
    // first pass: find max frequency
    int maxc = 1, curc = 1;
    for (int i = 1; i < n; ++i) {
        if (sorted[i] == sorted[i-1]) curc++;
        else { if (curc > maxc) maxc = curc; curc = 1; }
    }
    if (curc > maxc) maxc = curc;

    // second pass: print all values with freq == maxc
    printf("[");
    curc = 1;
    int first = 1;
    for (int i = 1; i <= n; ++i) {
        if (i < n && sorted[i] == sorted[i-1]) curc++;
        else {
            if (curc == maxc) {
                if (!first) printf(", ");
                printf("%d", sorted[i-1]);
                first = 0;
            }
            curc = 1;
        }
    }
    printf("]");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ints...>\n", argv[0]);
        return 1;
    }
    int n = argc - 1;
    int *a = (int*)malloc(n * sizeof(int));
    if (!a) { perror("malloc"); return 1; }

    for (int i = 0; i < n; ++i) a[i] = atoi(argv[i+1]);
    qsort(a, n, sizeof(int), cmp_int);

    double m = mean(a, n);
    double med = median(a, n);

    printf("Input (sorted): ");
    for (int i = 0; i < n; ++i) printf("%d%s", a[i], (i+1<n?", ":""));
    printf("\n");

    printf("Mean: %.6f\n", m);
    printf("Median: %.6f\n", med);
    printf("Mode: ");
    print_modes(a, n);
    printf("\n");

    free(a);
    return 0;
}
