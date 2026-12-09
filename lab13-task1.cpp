#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Student {
    int id;
    int marks;
};

void printRecords(Student arr[], int n) {
    if (n == 0) {
        cout << "(empty)" << endl;
        return;
    }
    for (int i = 0; i < n; i++) {
        cout << arr[i].id << "(" << arr[i].marks << ") ";
        if ((i + 1) % 10 == 0 && i + 1 < n)
            cout << endl;
    }
    cout << endl;
}

void printCount(int count[], int k, int minVal) {
    for (int i = 0; i < k; i++) {
        if (i % 20 == 0)
            cout << "  marks " << setw(4) << i + minVal << ": ";
        cout << setw(3) << count[i];
        if ((i + 1) % 20 == 0 || i == k - 1)
            cout << endl;
    }
}

// Stable counting sort by marks - O(n + k)
void countingSort(Student arr[], int n, bool verbose) {
    if (n <= 1)
        return;

    int minVal = arr[0].marks, maxVal = arr[0].marks;
    for (int i = 1; i < n; i++) {
        if (arr[i].marks < minVal) minVal = arr[i].marks;
        if (arr[i].marks > maxVal) maxVal = arr[i].marks;
    }
    int k = maxVal - minVal + 1;

    if (k > 10 * n && k > 1000) {
        cout << "WARNING: range k = " << k << " is much larger than n = " << n
             << ", so counting sort wastes memory (" << k << " counters for "
             << n << " records)." << endl;
    }

    int* count = new int[k]();
    Student* output = new Student[n];

    for (int i = 0; i < n; i++)
        count[arr[i].marks - minVal]++;

    if (verbose) {
        cout << "\ncount[] before prefix sums (minVal = " << minVal
             << ", maxVal = " << maxVal << ", k = " << k << "):" << endl;
        printCount(count, k, minVal);
    }

    for (int i = 1; i < k; i++)
        count[i] += count[i - 1];

    if (verbose) {
        cout << "\ncount[] after prefix sums:" << endl;
        printCount(count, k, minVal);
    }

    // right to left keeps equal marks in their original order
    for (int i = n - 1; i >= 0; i--)
        output[--count[arr[i].marks - minVal]] = arr[i];

    for (int i = 0; i < n; i++)
        arr[i] = output[i];
    delete[] count;
    delete[] output;
}

// Insertion sort by marks - O(n^2)
void insertionSort(Student arr[], int n) {
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].marks > key.marks) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

bool isSorted(Student arr[], int n) {
    for (int i = 1; i < n; i++)
        if (arr[i - 1].marks > arr[i].marks)
            return false;
    return true;
}

bool checkStability(Student arr[], int n, int marks) {
    int lastId = -1;
    cout << "Students with marks " << marks << " after sorting (ids): ";
    bool stable = true;
    for (int i = 0; i < n; i++) {
        if (arr[i].marks == marks) {
            cout << arr[i].id << " ";
            if (arr[i].id < lastId)
                stable = false;
            lastId = arr[i].id;
        }
    }
    cout << endl;
    return stable;
}

int main() {
    Student s[] = {
        {101, 88}, {102, -12}, {103, 75}, {104, 140}, {105, 0},
        {106, 75}, {107, -45}, {108, 62}, {109, 75}, {110, 150},
        {111, 33}, {112, 75}, {113, -50}, {114, 98}, {115, 75},
        {116, 62}, {117, 12}, {118, -12}, {119, 120}, {120, 45}
    };
    int n = sizeof(s) / sizeof(s[0]);

    cout << "===== Input records: id(marks) =====" << endl;
    printRecords(s, n);

    countingSort(s, n, true);

    cout << "\n===== Sorted by marks (ascending) =====" << endl;
    printRecords(s, n);
    cout << "isSorted: " << (isSorted(s, n) ? "PASS" : "FAIL") << endl;

    cout << "\n===== Stability test =====" << endl;
    cout << "Input order of the students with marks 75: 103 106 109 112 115" << endl;
    bool stable = checkStability(s, n, 75);
    cout << "Equal-key order unchanged: " << (stable ? "YES (stable)" : "NO") << endl;

    cout << "\n===== Edge cases =====" << endl;
    Student empty[1];
    countingSort(empty, 0, false);
    cout << "Empty array      -> ";
    printRecords(empty, 0);

    Student one[] = {{201, -7}};
    countingSort(one, 1, false);
    cout << "Single element   -> ";
    printRecords(one, 1);

    Student same[] = {{301, 50}, {302, 50}, {303, 50}, {304, 50}};
    countingSort(same, 4, false);
    cout << "All equal        -> ";
    printRecords(same, 4);

    Student wide[] = {{401, 1000000}, {402, -1000000}, {403, 5}, {404, -3}};
    cout << "Very large range -> ";
    countingSort(wide, 4, false);
    cout << "                    ";
    printRecords(wide, 4);

    cout << "\n===== Benchmark (random marks -50 to 150) =====" << endl;
    cout << left << setw(10) << "n" << setw(22) << "Counting sort (ms)"
         << setw(22) << "Insertion sort (ms)" << "Both sorted?" << endl;
    srand(572945);
    int sizes[] = {1000, 10000, 100000};
    for (int t = 0; t < 3; t++) {
        int size = sizes[t];
        Student* a = new Student[size];
        Student* b = new Student[size];
        for (int i = 0; i < size; i++) {
            a[i].id = i;
            a[i].marks = rand() % 201 - 50;
            b[i] = a[i];
        }

        // averaged over many runs because one run is under 1 ms
        int reps = 1000000 / size;
        Student* work = new Student[size];
        clock_t start = clock();
        for (int r = 0; r < reps; r++) {
            for (int i = 0; i < size; i++) work[i] = a[i];
            countingSort(work, size, false);
        }
        double countMs = 1000.0 * (clock() - start) / CLOCKS_PER_SEC / reps;

        start = clock();
        insertionSort(b, size);
        double insMs = 1000.0 * (clock() - start) / CLOCKS_PER_SEC;

        bool ok = isSorted(work, size) && isSorted(b, size);
        cout << left << setw(10) << size << setw(22) << fixed << setprecision(3) << countMs
             << setw(22) << insMs << (ok ? "PASS" : "FAIL") << endl;
        delete[] a;
        delete[] b;
        delete[] work;
    }
    return 0;
}
