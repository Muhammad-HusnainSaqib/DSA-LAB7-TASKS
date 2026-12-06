#include <iostream>
using namespace std;

struct Patient { char name[40]; int urgency, arrival; };
Patient a[100], temp[100];
int comparisons = 0;

void printPart(int l, int r) {
    if (l > r) return;
    cout << a[l].name << "(" << a[l].urgency << ") ";
    printPart(l + 1, r);
}

bool beforeOrEqual(Patient x, Patient y) {
    comparisons++;
    if (x.urgency != y.urgency) return x.urgency > y.urgency;
    return x.arrival <= y.arrival;
}

void printRange(int l, int r) {
    if (l > r) return;
    cout << a[l].name << "(" << a[l].urgency << "," << a[l].arrival << ") ";
    printRange(l + 1, r);
}

void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cout << "Cut [" << l + 1 << ".." << r + 1 << "]: left: ";
    printPart(l, mid);
    cout << " | right: ";
    printPart(mid + 1, r);
    cout << endl;
    mergeSort(l, mid);
    mergeSort(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (beforeOrEqual(a[i], a[j])) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= r) temp[k++] = a[j++];
    i = l;
    while (i <= r) { a[i] = temp[i]; i++; }
    cout << "Join result: ";
    printRange(l, r);
    cout << endl;
}

int main() {
    int n;
    cout << "Number of patients (1-100): "; cin >> n;
    if (n < 1 || n > 100) { cout << "Invalid N.\n"; return 0; }
    int i = 0;
    while (i < n) {
        cout << "Name, urgency (1-100), arrival order for patient " << i + 1 << ": ";
        cin >> a[i].name >> a[i].urgency >> a[i].arrival;
        if (a[i].urgency < 1 || a[i].urgency > 100) { cout << "Invalid urgency.\n"; return 0; }
        i++;
    }
    mergeSort(0, n - 1);
    cout << "Final list: "; printRange(0, n - 1);
    cout << "\nComparisons: " << comparisons << endl;
    cout << "First patient: " << a[0].name << endl;
    return 0;
}

