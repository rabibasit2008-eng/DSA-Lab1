#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <climits>
using namespace std;

struct Date {
    int d, m, y;
};

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

bool isSorted(int arr[], int n) {
    for (int i = 1; i < n; i++)
        if (arr[i - 1] > arr[i])
            return false;
    return true;
}

void check(const char* name, bool ok) {
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << name << endl;
}

// Stable counting sort on one digit - O(n + base)
void countingByDigit(int arr[], int n, long long exp, int base) {
    int* count = new int[base]();
    int* output = new int[n];
    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % base]++;
    for (int i = 1; i < base; i++)
        count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--)
        output[--count[(arr[i] / exp) % base]] = arr[i];
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
    delete[] count;
    delete[] output;
}

// LSD radix sort, base 10 (non-negatives) - O(d(n + 10))
int radixSort10(int arr[], int n, bool print) {
    if (n == 0) return 0;
    int maxVal = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > maxVal) maxVal = arr[i];

    int passes = 0;
    for (long long exp = 1; maxVal / exp > 0; exp *= 10) {
        countingByDigit(arr, n, exp, 10);
        passes++;
        if (print) {
            cout << "  Pass " << passes << " (exp = " << exp << "): ";
            printArray(arr, n);
        }
    }
    return passes;
}

// Radix sort with negatives: sort |negatives| and non-negatives separately
int radixSortWithNegatives(int arr[], int n, bool print) {
    int* neg = new int[n];
    int* pos = new int[n];
    int nc = 0, pc = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] < 0) neg[nc++] = -arr[i];
        else            pos[pc++] = arr[i];
    }
    if (print) cout << " Negatives (absolute values):" << endl;
    int passes = radixSort10(neg, nc, print);
    if (print) cout << " Non-negatives:" << endl;
    passes += radixSort10(pos, pc, print);

    int k = 0;
    for (int i = nc - 1; i >= 0; i--)
        arr[k++] = -neg[i];
    for (int i = 0; i < pc; i++)
        arr[k++] = pos[i];
    delete[] neg;
    delete[] pos;
    return passes;
}

// Stable counting sort on one byte - O(n + 256)
void countingByByte(unsigned int arr[], int n, int shift) {
    int count[256] = {0};
    unsigned int* output = new unsigned int[n];
    for (int i = 0; i < n; i++)
        count[(arr[i] >> shift) & 255]++;
    for (int i = 1; i < 256; i++)
        count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--)
        output[--count[(arr[i] >> shift) & 255]] = arr[i];
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
    delete[] output;
}

// Base-256 radix sort: flip the sign bit so negatives sort first - O(4(n + 256))
int radixSort256(int arr[], int n) {
    unsigned int* keys = new unsigned int[n];
    for (int i = 0; i < n; i++)
        keys[i] = (unsigned int)arr[i] ^ 0x80000000u;
    int passes = 0;
    for (int shift = 0; shift <= 24; shift += 8) {
        countingByByte(keys, n, shift);
        passes++;
    }
    for (int i = 0; i < n; i++)
        arr[i] = (int)(keys[i] ^ 0x80000000u);
    delete[] keys;
    return passes;
}

// Lomuto partition (Lab 12)
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Quick sort (Lab 12) - O(n log n) average
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

int dateKey(const Date& x, int field) {
    if (field == 0) return x.d;
    if (field == 1) return x.m;
    return x.y;
}

void printDates(Date arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << setfill('0') << setw(2) << arr[i].d << "/" << setw(2) << arr[i].m
             << "/" << arr[i].y << setfill(' ') << "  ";
        if ((i + 1) % 8 == 0 && i + 1 < n) cout << endl << "  ";
    }
    cout << endl;
}

// Stable counting sort of dates on one field - O(n + k)
void countingSortDates(Date arr[], int n, int field) {
    int minVal = dateKey(arr[0], field), maxVal = minVal;
    for (int i = 1; i < n; i++) {
        int v = dateKey(arr[i], field);
        if (v < minVal) minVal = v;
        if (v > maxVal) maxVal = v;
    }
    int k = maxVal - minVal + 1;
    int* count = new int[k]();
    Date* output = new Date[n];
    for (int i = 0; i < n; i++)
        count[dateKey(arr[i], field) - minVal]++;
    for (int i = 1; i < k; i++)
        count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--)
        output[--count[dateKey(arr[i], field) - minVal]] = arr[i];
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
    delete[] count;
    delete[] output;
}

bool isSortedDates(Date arr[], int n) {
    for (int i = 1; i < n; i++) {
        const Date& a = arr[i - 1];
        const Date& b = arr[i];
        if (a.y != b.y) { if (a.y > b.y) return false; }
        else if (a.m != b.m) { if (a.m > b.m) return false; }
        else if (a.d > b.d) return false;
    }
    return true;
}

int rand32() {
    unsigned int u = ((unsigned int)rand() << 30) ^ ((unsigned int)rand() << 15) ^ (unsigned int)rand();
    int x = (int)u;
    return x == INT_MIN ? 0 : x;
}

int main() {
    cout << "===== 1. Base-10 radix sort (non-negatives) =====" << endl;
    int a[] = {170, 45, 75, 90, 802, 24, 2, 66};
    int na = sizeof(a) / sizeof(a[0]);
    cout << "  Input:  ";
    printArray(a, na);
    int p10 = radixSort10(a, na, true);
    cout << "  Sorted: ";
    printArray(a, na);
    cout << "  Passes: " << p10 << endl;
    check("base 10, non-negatives", isSorted(a, na));

    cout << "\n===== 2. Negative numbers (base 10) =====" << endl;
    int b[] = {170, -45, 75, -90, 802, 24, -2, 66, 0};
    int nb = sizeof(b) / sizeof(b[0]);
    cout << " Input:  ";
    printArray(b, nb);
    radixSortWithNegatives(b, nb, true);
    cout << " Sorted: ";
    printArray(b, nb);
    check("base 10, with negatives", isSorted(b, nb));

    cout << "\n===== 3. Base-256 radix sort (sign bit flipped) =====" << endl;
    int c[] = {170, -45, 75, -90, 802, 24, -2, 66, 0, INT_MAX, INT_MIN, -100000, 65536};
    int nc = sizeof(c) / sizeof(c[0]);
    cout << "  Input:  ";
    printArray(c, nc);
    int p256 = radixSort256(c, nc);
    cout << "  Sorted: ";
    printArray(c, nc);
    cout << "  Passes: " << p256 << endl;
    check("base 256, with negatives and INT_MIN/INT_MAX", isSorted(c, nc));

    cout << "\n===== 4. Date sorting (LSD: day -> month -> year) =====" << endl;
    Date dates[] = {
        {15, 8, 2024}, {3, 1, 2025}, {28, 2, 2024}, {15, 8, 2023}, {1, 12, 2024},
        {9, 12, 2025}, {31, 3, 2023}, {14, 2, 2025}, {3, 1, 2024}, {23, 3, 2024},
        {25, 12, 2023}, {1, 1, 2025}, {16, 12, 2024}, {7, 7, 2023}, {28, 2, 2025},
        {9, 12, 2024}
    };
    int nd = sizeof(dates) / sizeof(dates[0]);
    cout << "  Input:" << endl << "  ";
    printDates(dates, nd);
    const char* names[] = {"day", "month", "year"};
    for (int f = 0; f < 3; f++) {
        countingSortDates(dates, nd, f);
        cout << "  After sorting by " << names[f] << ":" << endl << "  ";
        printDates(dates, nd);
    }
    check("dates in chronological order", isSortedDates(dates, nd));

    const int N = 100000, REPS = 20;
    cout << "\n===== 5. Benchmark: n = " << N << " random 32-bit ints (avg of "
         << REPS << " runs) =====" << endl;
    srand(572945);
    int* data = new int[N];
    for (int i = 0; i < N; i++)
        data[i] = rand32();
    int* work = new int[N];

    int passes10 = 0, passes256 = 0;
    clock_t start = clock();
    for (int r = 0; r < REPS; r++) {
        for (int i = 0; i < N; i++) work[i] = data[i];
        passes10 = radixSortWithNegatives(work, N, false);
    }
    double t10 = 1000.0 * (clock() - start) / CLOCKS_PER_SEC / REPS;
    bool ok10 = isSorted(work, N);

    start = clock();
    for (int r = 0; r < REPS; r++) {
        for (int i = 0; i < N; i++) work[i] = data[i];
        passes256 = radixSort256(work, N);
    }
    double t256 = 1000.0 * (clock() - start) / CLOCKS_PER_SEC / REPS;
    bool ok256 = isSorted(work, N);

    start = clock();
    for (int r = 0; r < REPS; r++) {
        for (int i = 0; i < N; i++) work[i] = data[i];
        quickSort(work, 0, N - 1);
    }
    double tq = 1000.0 * (clock() - start) / CLOCKS_PER_SEC / REPS;
    bool okq = isSorted(work, N);

    cout << left << setw(26) << "  Algorithm" << setw(10) << "Passes" << "Time (ms)" << endl;
    cout << fixed << setprecision(2);
    cout << setw(26) << "  Radix sort, base 10" << setw(10) << passes10 << t10 << endl;
    cout << setw(26) << "  Radix sort, base 256" << setw(10) << passes256 << t256 << endl;
    cout << setw(26) << "  Quick sort (Lab 12)" << setw(10) << "-" << tq << endl;
    check("base 10, 100,000 random ints", ok10);
    check("base 256, 100,000 random ints", ok256);
    check("quick sort, 100,000 random ints", okq);

    delete[] data;
    delete[] work;
    return 0;
}
