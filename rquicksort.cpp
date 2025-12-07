#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

long long comparisons = 0;   // global counter

int partitionRandom(vector<int> &a, int low, int high) {
    int pivotIndex = low + rand() % (high - low + 1);
    swap(a[pivotIndex], a[high]);      // move random pivot to end
    int pivot = a[high];

    int i = low - 1;
    for (int j = low; j < high; ++j) {
        comparisons++;                 // comparison with pivot
        if (a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

void randomizedQuickSort(vector<int> &a, int low, int high) {
    if (low < high) {
        int p = partitionRandom(a, low, high);
        randomizedQuickSort(a, low, p - 1);
        randomizedQuickSort(a, p + 1, high);
    }
}

int main() {
    srand((unsigned)time(nullptr));
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter elements:\n";
    for (int i = 0; i < n; ++i) cin >> a[i];

    randomizedQuickSort(a, 0, n - 1);

    cout << "Sorted array:\n";
    for (int x : a) cout << x << " ";
    cout << "\nNumber of comparisons: " << comparisons << "\n";
    return 0;
}
