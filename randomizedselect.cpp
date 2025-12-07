#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

int partitionRandom(vector<int> &a, int low, int high) {
    int pivotIndex = low + rand() % (high - low + 1);
    swap(a[pivotIndex], a[high]);
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

// ith is 1-based order statistic
int randomizedSelect(vector<int> &a, int low, int high, int ith) {
    if (low == high) return a[low];

    int q = partitionRandom(a, low, high);
    int k = q - low + 1;   // order of pivot

    if (ith == k) return a[q];
    else if (ith < k) return randomizedSelect(a, low, q - 1, ith);
    else return randomizedSelect(a, q + 1, high, ith - k);
}

int main() {
    srand((unsigned)time(nullptr));
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter elements:\n";
    for (int i = 0; i < n; ++i) cin >> a[i];

    int ith;
    cout << "Enter i (1-based index of smallest element you want): ";
    cin >> ith;

    if (ith < 1 || ith > n) {
        cout << "Invalid i\n";
        return 0;
    }

    int ans = randomizedSelect(a, 0, n - 1, ith);
    cout << ith << "th smallest element = " << ans << "\n";
    return 0;
}
