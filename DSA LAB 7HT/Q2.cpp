#include <iostream>
using namespace std;

int a[100], n, k, swaps = 0, skipped = 0;

void printArray(int i) {
    if (i == n) { cout << endl; return; }
    cout << a[i] << " "; printArray(i + 1);
}

void doSwap(int i, int j) {
    if (i == j) return;
    int t = a[i]; a[i] = a[j]; a[j] = t; swaps++;
}

int partition(int low, int high) {
    int pivot = a[high];
    int i = low;
    int j = low;
    while (j < high) {
        if (a[j] <= pivot) { doSwap(i, j); i++; }
        j++;
    }
    doSwap(i, high);
    cout << "Reference " << pivot << " placed at position " << i + 1 << ": ";
    printArray(0);
    return i;
}

void selectK(int low, int high) {
    if (low > high) return;
    int p = partition(low, high);
    if (p == k - 1) return;
    if (k - 1 < p) {
        if (p + 1 <= high) skipped++;
        selectK(low, p - 1);
    } else {
        if (low <= p - 1) skipped++;
        selectK(p + 1, high);
    }
}

int main() {
    cout << "Number of parcels (1-100): "; cin >> n;
    if (n < 1 || n > 100) { cout << "Invalid N.\n"; return 0; }
    int i = 0;
    while (i < n) { cout << "Weight " << i + 1 << ": "; cin >> a[i++]; }
    cout << "Enter K (1 = lightest): "; cin >> k;
    if (k < 1 || k > n) { cout << "Invalid K.\n"; return 0; }
    selectK(0, n - 1);
    cout << "K-th lightest weight: " << a[k - 1] << endl;
    cout << "Swaps: " << swaps << endl;
    cout << "Groups skipped: " << skipped << endl;
    return 0;
}

