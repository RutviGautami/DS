#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 5000

static void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

static void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) swap(&a[j], &a[j + 1]);
}

static void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[minIdx]) minIdx = j;
        if (minIdx != i) swap(&a[i], &a[minIdx]);
    }
}

static void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

static void mergeArr(int a[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = (int *)malloc((size_t)n1 * sizeof(int));
    int *R = (int *)malloc((size_t)n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) a[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
    free(L);
    free(R);
}

static void mergeSort(int a[], int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    mergeArr(a, l, m, r);
}

static int partitionArr(int a[], int low, int high) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] < pivot) {
            i++;
            swap(&a[i], &a[j]);
        }
    }
    swap(&a[i + 1], &a[high]);
    return i + 1;
}

static void quickSort(int a[], int low, int high) {
    if (low < high) {
        int p = partitionArr(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

static void heapify(int a[], int n, int i) {
    int largest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) {
        swap(&a[i], &a[largest]);
        heapify(a, n, largest);
    }
}

static void heapSort(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(&a[0], &a[i]);
        heapify(a, i, 0);
    }
}

static void countingSort(int a[], int n) {
    int maxVal = a[0];
    for (int i = 1; i < n; i++) if (a[i] > maxVal) maxVal = a[i];
    int *cnt = (int *)calloc((size_t)(maxVal + 1), sizeof(int));
    int *out = (int *)malloc((size_t)n * sizeof(int));
    for (int i = 0; i < n; i++) cnt[a[i]]++;
    for (int i = 1; i <= maxVal; i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) out[--cnt[a[i]]] = a[i];
    memcpy(a, out, (size_t)n * sizeof(int));
    free(cnt);
    free(out);
}

static void radixSort(int a[], int n) {
    int maxVal = a[0];
    for (int i = 1; i < n; i++) if (a[i] > maxVal) maxVal = a[i];
    int *out = (int *)malloc((size_t)n * sizeof(int));
    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        int cnt[10] = {0};
        for (int i = 0; i < n; i++) cnt[(a[i] / exp) % 10]++;
        for (int i = 1; i < 10; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) out[--cnt[(a[i] / exp) % 10]] = a[i];
        memcpy(a, out, (size_t)n * sizeof(int));
    }
    free(out);
}

static void mergeWrapper(int a[], int n) { mergeSort(a, 0, n - 1); }
static void quickWrapper(int a[], int n) { quickSort(a, 0, n - 1); }

static void benchmark(const char *name, void (*fn)(int *, int), const int base[], int n) {
    int *copy = (int *)malloc((size_t)n * sizeof(int));
    memcpy(copy, base, (size_t)n * sizeof(int));
    clock_t start = clock();
    fn(copy, n);
    clock_t end = clock();
    double ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    printf("%-16s | N = %d | Time = %8.3f ms\n", name, n, ms);
    free(copy);
}

int main(void) {
    int base[SIZE];
    srand(42);
    for (int i = 0; i < SIZE; i++) base[i] = rand() % 10000;

    printf("Comparative Study of Sorting Algorithms (Random Array, N=%d)\n", SIZE);
    printf("-------------------------------------------------------------\n");
    benchmark("Bubble Sort", bubbleSort, base, SIZE);
    benchmark("Selection Sort", selectionSort, base, SIZE);
    benchmark("Insertion Sort", insertionSort, base, SIZE);
    benchmark("Merge Sort", mergeWrapper, base, SIZE);
    benchmark("Quick Sort", quickWrapper, base, SIZE);
    benchmark("Heap Sort", heapSort, base, SIZE);
    benchmark("Counting Sort", countingSort, base, SIZE);
    benchmark("Radix Sort", radixSort, base, SIZE);
    return 0;
}
