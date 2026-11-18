#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void bs(int *a, int n) {
    for (int e = n - 1; e > 0; e--) {
        int s = 0;

        for (int j = 0; j < e; j++) {
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                s = 1;
            }
        }

        if (!s) {
            break;
        }
    }
}

void is(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int v= a[i];
        int j = i - 1;

        while (j >= 0 && a[j] > v) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = v;
    }
}

void ms(int *a, int *t, int lt, int rt) {
    if (rt - lt <= 1) {
        return;
    }

    int mid = lt + (rt - lt) / 2;

    ms(a, t, lt, mid);
    ms(a, t, mid, rt);

    int i = lt;
    int j = mid;
    int k = lt;

    while (i < mid && j < rt) {
        if (a[i] <= a[j]) {
            t[k++] = a[i++];
        } else {
            t[k++] = a[j++];
        }
    }

    while (i < mid) {
        t[k++] = a[i++];
    }

    while (j < rt) {
        t[k++] = a[j++];
    }

    for (i = lt; i < rt; i++) {
        a[i] = t[i];
    }
}

int iss(int *a, int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int mass[] = {10, 1000, 10000, 100000};
    double seconds[3];

    printf("N   Bs  Is   Ms\n");
    
    for (int t = 0; t < 4; t++) {
        int n = mass[t];
        int bytes = n * 4;

        int *source = malloc(bytes); //
        int *a = malloc(bytes); //
        int *t = malloc(bytes); //

        for (int i = 0; i < n; i++) {
            source[i] = rand(); //
        }

        for (int j = 0; j < 3; j++) {
            memcpy(a, source, bytes); //
            clock_t st = clock(); //

            if(j == 0){
                bs(a, n);
            }else if(j == 1){
                iss(a, n);
            }else{
                ms(a, t, 0, n);
            }

            clock_t e = clock(); //
            seconds[j] = (double)(e-st) / CLOCKS_PER_SEC; //
        }

        printf("%d  %f  %f  %f\n", n, seconds[0], seconds[1], seconds[2]);
        free(source);
        free(a);
        free(t);
    }

    return 0;
}