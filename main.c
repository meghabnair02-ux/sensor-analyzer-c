/*
 Sensor Data Analyzer in C
 - Dynamic allocation of a 2D sensor matrix
 - Maximum-sum submatrix (2D Kadane variant)
 - Column-wise statistics
 - Threshold filtering
 - Save results to file
 - Clean modular code, error checks, comments
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* -------------------- STRUCTURE -------------------- */
typedef struct {
    int rows;
    int cols;
    int **data;
} SensorMatrix;

/* -------------------- MEMORY MANAGEMENT -------------------- */
SensorMatrix* createMatrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        fprintf(stderr, "Invalid matrix dimensions\n");
        return NULL;
    }

    SensorMatrix *m = (SensorMatrix*)malloc(sizeof(SensorMatrix));
    if (!m) { perror("malloc"); return NULL; }

    m->rows = rows;
    m->cols = cols;

    m->data = (int**)malloc(rows * sizeof(int*));
    if (!m->data) { perror("malloc"); free(m); return NULL; }

    for (int i = 0; i < rows; i++) {
        m->data[i] = (int*)malloc(cols * sizeof(int));
        if (!m->data[i]) {
            perror("malloc");
            for (int k = 0; k < i; k++) free(m->data[k]);
            free(m->data);
            free(m);
            return NULL;
        }
    }
    return m;
}

void freeMatrix(SensorMatrix *m) {
    if (!m) return;
    for (int i = 0; i < m->rows; i++) free(m->data[i]);
    free(m->data);
    free(m);
}

/* -------------------- INPUT / PRINT -------------------- */
int safeScanInt() {
    int x;
    if (scanf("%d", &x) != 1) {
        fprintf(stderr, "Invalid input. Exiting.\n");
        exit(EXIT_FAILURE);
    }
    return x;
}

void readMatrix(SensorMatrix *m) {
    printf("\nEnter matrix values (row-wise):\n");
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("m[%d][%d]: ", i, j);
            m->data[i][j] = safeScanInt();
        }
    }
}

void printMatrix(SensorMatrix *m) {
    printf("\nMatrix (%dx%d):\n", m->rows, m->cols);
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) printf("%6d ", m->data[i][j]);
        printf("\n");
    }
}

/* -------------------- MAX SUM SUBMATRIX (2D Kadane) -------------------- */
/* Returns maximum submatrix sum */
int maxSubMatrix(SensorMatrix *m) {
    int maxSum = INT_MIN;

    for (int left = 0; left < m->cols; left++) {
        int *temp = (int*)calloc(m->rows, sizeof(int));
        if (!temp) { perror("calloc"); exit(EXIT_FAILURE); }

        for (int right = left; right < m->cols; right++) {
            for (int i = 0; i < m->rows; i++) temp[i] += m->data[i][right];

            // 1D Kadane on temp
            int currentSum = temp[0];
            int best = temp[0];
            for (int i = 1; i < m->rows; i++) {
                if (currentSum < 0) currentSum = temp[i];
                else currentSum += temp[i];
                if (currentSum > best) best = currentSum;
            }
            if (best > maxSum) maxSum = best;
        }
        free(temp);
    }
    return maxSum;
}

/* -------------------- COLUMN STATISTICS -------------------- */
void printColumnStatistics(SensorMatrix *m) {
    printf("\nColumn-wise sums and averages:\n");
    for (int j = 0; j < m->cols; j++) {
        long sum = 0;
        for (int i = 0; i < m->rows; i++) sum += m->data[i][j];
        double avg = (double)sum / m->rows;
        printf("Column %d: sum = %ld, avg = %.2f\n", j, sum, avg);
    }
}

/* -------------------- THRESHOLD FILTER -------------------- */
void thresholdFilter(SensorMatrix *m, int threshold) {
    printf("\nCells above threshold %d:\n", threshold);
    int found = 0;
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            if (m->data[i][j] > threshold) {
                printf("(%d,%d) = %d\n", i, j, m->data[i][j]);
                found = 1;
            }
        }
    }
    if (!found) printf("None\n");
}

/* -------------------- FILE OUTPUT -------------------- */
void writeResultsToFile(const char *filename, int maxSum, SensorMatrix *m, int threshold) {
    FILE *f = fopen(filename, "w");
    if (!f) { perror("fopen"); return; }

    fprintf(f, "Maximum Sum Submatrix = %d\n", maxSum);
    fprintf(f, "Matrix dimensions: %d x %d\n", m->rows, m->cols);
    fprintf(f, "Cells above threshold %d:\n", threshold);
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            if (m->data[i][j] > threshold) fprintf(f, "(%d,%d)=%d\n", i, j, m->data[i][j]);
        }
    }
    fclose(f);
    printf("\nResults written to %s\n", filename);
}

/* -------------------- MAIN -------------------- */
int main(void) {
    printf("=== Sensor Data Analyzer ===\n");

    printf("Enter number of rows: ");
    int rows = safeScanInt();
    printf("Enter number of columns: ");
    int cols = safeScanInt();

    SensorMatrix *m = createMatrix(rows, cols);
    if (!m) return EXIT_FAILURE;

    readMatrix(m);
    printMatrix(m);

    int maxSum = maxSubMatrix(m);
    printf("\nMaximum Sum Submatrix = %d\n", maxSum);

    printColumnStatistics(m);

    printf("\nEnter threshold value: ");
    int threshold = safeScanInt();
    thresholdFilter(m, threshold);

    writeResultsToFile("analysis_output.txt", maxSum, m, threshold);

    freeMatrix(m);
    printf("\nProgram finished successfully.\n");
    return 0;
}
