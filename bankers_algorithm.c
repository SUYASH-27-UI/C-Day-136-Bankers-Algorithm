
#include <stdio.h>

#define MAX 10

int main() {
    int n, m;

    int allocation[MAX][MAX];
    int maximum[MAX][MAX];
    int need[MAX][MAX];

    int available[MAX];
    int work[MAX];
    int finish[MAX] = {0};
    int safeSequence[MAX];

    printf("===== BANKER'S ALGORITHM =====\n");

    printf("Enter number of processes (1-%d): ", MAX);
    scanf("%d", &n);

    printf("Enter number of resource types (1-%d): ", MAX);
    scanf("%d", &m);

    if (n < 1 || n > MAX || m < 1 || m > MAX) {
        printf("Invalid input size.\n");
        return 1;
    }

    printf("\nEnter Allocation Matrix:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &allocation[i][j]);

            if (allocation[i][j] < 0) {
                printf("Invalid negative allocation.\n");
                return 1;
            }
        }
    }

    printf("\nEnter Maximum Matrix:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &maximum[i][j]);

            if (maximum[i][j] < allocation[i][j]) {
                printf("Maximum cannot be less than allocation.\n");
                return 1;
            }

            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    printf("\nEnter Available Resources:\n");

    for (int j = 0; j < m; j++) {
        scanf("%d", &available[j]);

        if (available[j] < 0) {
            printf("Invalid available resources.\n");
            return 1;
        }

        work[j] = available[j];
    }

    printf("\nNeed Matrix:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    int count = 0;

    while (count < n) {
        int found = 0;

        for (int i = 0; i < n; i++) {

            if (finish[i] == 0) {
                int canExecute = 1;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        canExecute = 0;
                        break;
                    }
                }

                if (canExecute) {
                    for (int j = 0; j < m; j++) {
                        work[j] += allocation[i][j];
                    }

                    safeSequence[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (!found) {
            break;
        }
    }

    if (count == n) {
        printf("\nSystem is in a SAFE STATE.\n");
        printf("Safe Sequence: ");

        for (int i = 0; i < n; i++) {
            printf("P%d", safeSequence[i]);

            if (i < n - 1) {
                printf(" -> ");
            }
        }

        printf("\n");
    } else {
        printf("\nSystem is NOT in a safe state.\n");
        printf("No complete safe sequence exists.\n");
    }

    return 0;
}
