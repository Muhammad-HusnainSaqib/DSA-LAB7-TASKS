#include <iostream>
using namespace std;

int a[100], n, k, swaps = 0, skipped = 0;

void printArray(int i, int end) {
    if (i > end) { cout << endl; return; }
    cout << a[i] << " "; printArray(i + 1, end);
}

void doSwap(int i, int j) {
    if (i == j) return;
    int t = a[i]; a[i] = a[j]; a[j] = t; swaps++;
}

int partitionDescending(int low, int high) {
    int pivot = a[low], boundary = low, j = low + 1;
    while (j <= high) {
        if (a[j] > pivot) { boundary++; doSwap(boundary, j); }
        j++;
    }
    doSwap(low, boundary);
    cout << "Reference " << pivot << " placed at position " << boundary + 1 << ": ";
    printArray(0, n - 1);
    return boundary;
}

void topKSort(int low, int high) {
    if (low >= high || low >= k) return;
    int p = partitionDescending(low, high);
    if (p >= k) {
        if (p + 1 <= high) skipped++;
        topKSort(low, p - 1);
    } else {
        topKSort(low, p - 1);
        if (p + 1 < k) topKSort(p + 1, high);
        else if (p + 1 <= high) skipped++;
    }
}

int main() {
    cout << "Number of students (1-100): "; cin >> n;
    if (n < 1 || n > 100) { cout << "Invalid N.\n"; return 0; }
    int i = 0;
    while (i < n) { cout << "Marks " << i + 1 << ": "; cin >> a[i++]; }
    cout << "Enter K (top students): "; cin >> k;
    if (k < 1 || k > n) { cout << "Invalid K.\n"; return 0; }
    topKSort(0, n - 1);
    cout << "Top " << k << " marks: "; printArray(0, k - 1);
    cout << "Swaps: " << swaps << endl;
    cout << "Groups skipped: " << skipped << endl;
    return 0;
}

