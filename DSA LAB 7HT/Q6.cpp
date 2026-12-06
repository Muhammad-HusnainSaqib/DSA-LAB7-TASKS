#include <iostream>
using namespace std;

const int MAXN = 100;
int a[MAXN], temp[MAXN], tray[10][MAXN], trayCount[10], n;

void printArray(int i) {
    if (i == n) { cout << endl; return; }
    cout << a[i] << " "; printArray(i + 1);
}

void printTrayItems(int d, int i) {
    if (i == trayCount[d]) return;
    cout << tray[d][i] << " "; printTrayItems(d, i + 1);
}

void printTrays(int d) {
    if (d < 0) return;
    cout << d << ": "; printTrayItems(d, 0); cout << endl;
    printTrays(d - 1);
}

void digitPass(int exp, int round) {
    int d = 0;
    while (d < 10) { trayCount[d] = 0; d++; }
    int i = 0;
    while (i < n) {
        int digit = (a[i] / exp) % 10;
        tray[digit][trayCount[digit]++] = a[i]; i++;
    }
    int out = 0; d = 9;
    while (d >= 0) {
        int j = 0;
        while (j < trayCount[d]) temp[out++] = tray[d][j++];
        d--;
    }
    i = 0; while (i < n) { a[i] = temp[i]; i++; }
    cout << "Trays after round " << round << ":\n"; printTrays(9);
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
    cout << "Number of tickets (1-100): "; cin >> n;
    if (n < 1 || n > MAXN) { cout << "Invalid N.\n"; return 0; }
    int i = 0, maxValue = 0;
    while (i < n) {
        cout << "Ticket number (3 to 6 digits) " << i + 1 << ": "; cin >> a[i];
        if (a[i] < 100 || a[i] > 999999) { cout << "Invalid ticket.\n"; return 0; }
        if (a[i] > maxValue) maxValue = a[i];
        i++;
    }
    int exp = 1, round = 1;
    while (maxValue / exp > 0) { digitPass(exp, round++); exp *= 10; }
    cout << "Final descending list: "; printArray(0);
    cout << "Repeated ticket numbers:\n"; duplicateScan(0);
    return 0;
}

