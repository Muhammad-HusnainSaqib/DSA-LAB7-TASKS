#include <iostream>
using namespace std;

const int MAXN = 100, MAXDIGITS = 5;
int a[MAXN], temp[MAXN], box[10][MAXN], countBox[10];
int n;

void printArray(int i) {
    if (i == n) { cout << endl; return; }
    cout << a[i] << " "; printArray(i + 1);
}

void printBoxItems(int d, int i) {
    if (i == countBox[d]) return;
    cout << box[d][i] << " "; printBoxItems(d, i + 1);
}

void printBoxes(int d) {
    if (d == 10) return;
    cout << d << ": "; printBoxItems(d, 0); cout << endl;
    printBoxes(d + 1);
}

void digitPass(int exp, int round) {
    int d = 0;
    while (d < 10) { countBox[d] = 0; d++; }
    int i = 0;
    while (i < n) {
        int digit = (a[i] / exp) % 10;
        box[digit][countBox[digit]++] = a[i];
        i++;
    }
    d = 0;
    i = 0;
    while (d < 10) {
        int j = 0;
        while (j < countBox[d]) temp[i++] = box[d][j++];
        d++;
    }
    i = 0;
    while (i < n) { a[i] = temp[i]; i++; }
    cout << "Boxes after round " << round << ":\n"; printBoxes(0);
    cout << "List after round " << round << ": "; printArray(0);
}

void duplicateScan(int i) {
    if (i >= n) return;
    if (i == 0 || a[i] != a[i - 1]) {
        int count = 1, j = i + 1;
        while (j < n && a[j] == a[i]) { count++; j++; }
        if (count > 1) cout << a[i] << " appears " << count << " times\n";
    }
    duplicateScan(i + 1);
}

int main() {
    cout << "Number of codes (1-100): "; cin >> n;
    if (n < 1 || n > MAXN) { cout << "Invalid N.\n"; return 0; }
    int i = 0, maxValue = 0;
    while (i < n) {
        cout << "Positive code (1 to 5 digits) " << i + 1 << ": "; cin >> a[i];
        if (a[i] <= 0 || a[i] > 99999) { cout << "Invalid code.\n"; return 0; }
        if (a[i] > maxValue) maxValue = a[i];
        i++;
    }
    int exp = 1, round = 1;
    while (maxValue / exp > 0) { digitPass(exp, round++); exp *= 10; }
    cout << "Final sorted list: "; printArray(0);
    cout << "Repeated codes:\n"; duplicateScan(0);
    return 0;
}

