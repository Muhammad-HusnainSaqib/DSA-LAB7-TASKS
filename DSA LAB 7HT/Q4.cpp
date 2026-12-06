#include <iostream>
using namespace std;

struct Player { char name[40]; int runs, matches, original; };
Player a[100], temp[100];
int comparisons = 0, matchTieDecisions = 0;

void printRange(int l, int r) {
    if (l > r) return;
    cout << a[l].name << "(" << a[l].runs << " runs," << a[l].matches << " matches) ";
    printRange(l + 1, r);
}

bool comesFirst(Player x, Player y) {
    comparisons++;
    if (x.runs != y.runs) return x.runs > y.runs;
    if (x.matches != y.matches) { matchTieDecisions++; return x.matches < y.matches; }
    return x.original < y.original;
}

void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cout << "Cut [" << l + 1 << ".." << r + 1 << "]: left: ";
    printRange(l, mid); cout << " | right: "; printRange(mid + 1, r); cout << endl;
    mergeSort(l, mid); mergeSort(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (comesFirst(a[i], a[j])) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= r) temp[k++] = a[j++];
    i = l; while (i <= r) { a[i] = temp[i]; i++; }
    cout << "Join result: "; printRange(l, r); cout << endl;
}

int main() {
    int n;
    cout << "Number of players (1-100): "; cin >> n;
    if (n < 1 || n > 100) { cout << "Invalid N.\n"; return 0; }
    int i = 0;
    while (i < n) {
        cout << "Name, runs, matches for player " << i + 1 << ": ";
        cin >> a[i].name >> a[i].runs >> a[i].matches;
        a[i].original = i; i++;
    }
    mergeSort(0, n - 1);
    cout << "Final ranking: "; printRange(0, n - 1);
    cout << "\nComparisons: " << comparisons << endl;
    cout << "Ties decided by matches: " << matchTieDecisions << endl;
    return 0;
}

