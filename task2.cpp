
#include <iostream>
#include <string>
#include <utility>
using namespace std;

// Structure to store student information
struct Student {
    string name;
    int marks;
};

// Display student list
void display(Student arr[], int n) {

    for (int i = 0; i < n; i++) {
        cout << arr[i].name << " - "
             << arr[i].marks << endl;
    }
}

// Copy original array into another array
void copyArray(Student original[], Student copy[], int n) {

    for (int i = 0; i < n; i++) {
        copy[i] = original[i];
    }
}

// Bubble Sort
void bubbleSort(Student arr[], int n,
                long long &comparisons, long long &swaps) {

    for (int i = 0; i < n - 1; i++) {

        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {

            comparisons++;

            // Swap if marks are not in descending order
            if (arr[j].marks < arr[j + 1].marks) {

                swap(arr[j], arr[j + 1]);
                swaps++;

                swapped = true;
            }
        }

        // Stop if array is already sorted
        if (!swapped)
            break;
    }
}

// Selection Sort
void selectionSort(Student arr[], int n,
                   long long &comparisons, long long &swaps) {

    for (int i = 0; i < n - 1; i++) {

        int maxIndex = i;

        // Find student with maximum marks
        for (int j = i + 1; j < n; j++) {

            comparisons++;

            if (arr[j].marks > arr[maxIndex].marks) {
                maxIndex = j;
            }
        }

        // Move maximum marks to correct position
        if (maxIndex != i) {

            swap(arr[i], arr[maxIndex]);
            swaps++;
        }
    }
}

// Insertion Sort
void insertionSort(Student arr[], int n,
                   long long &comparisons, long long &swaps) {

    for (int i = 1; i < n; i++) {

        int j = i;

        // Move current student to correct position
        while (j > 0) {

            comparisons++;

            if (arr[j].marks > arr[j - 1].marks) {

                swap(arr[j], arr[j - 1]);
                swaps++;

                j--;
            }
            else {
                break;
            }
        }
    }
}

int main() {

    int n;

    cout << "Enter number of students: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of students.";
        return 0;
    }

    // Original array and three separate copies
    Student* original = new Student[n];
    Student* bubble = new Student[n];
    Student* selection = new Student[n];
    Student* insertion = new Student[n];

    // Take student information
    for (int i = 0; i < n; i++) {

        cout << "\nEnter name of student " << i + 1 << ": ";
        getline(cin >> ws, original[i].name);

        cout << "Enter marks: ";
        cin >> original[i].marks;
    }

    cout << "\nOriginal Unsorted List:\n";
    display(original, n);

    // Create three copies of original array
    copyArray(original, bubble, n);
    copyArray(original, selection, n);
    copyArray(original, insertion, n);

    // Counters for all three algorithms
    long long bc = 0, bs = 0;
    long long sc = 0, ss = 0;
    long long ic = 0, is = 0;

    // Apply Bubble Sort
    bubbleSort(bubble, n, bc, bs);

    cout << "\n--- Bubble Sort ---\n";
    display(bubble, n);
    cout << "Total Comparisons: " << bc << endl;
    cout << "Total Swaps: " << bs << endl;

    // Apply Selection Sort
    selectionSort(selection, n, sc, ss);

    cout << "\n--- Selection Sort ---\n";
    display(selection, n);
    cout << "Total Comparisons: " << sc << endl;
    cout << "Total Swaps: " << ss << endl;

    // Apply Insertion Sort
    insertionSort(insertion, n, ic, is);

    cout << "\n--- Insertion Sort ---\n";
    display(insertion, n);
    cout << "Total Comparisons: " << ic << endl;
    cout << "Total Swaps: " << is << endl;

    // Store results for comparison
    string algorithms[] = {
        "Bubble Sort", "Selection Sort", "Insertion Sort"
    };

    long long comparisons[] = {bc, sc, ic};
    long long swaps[] = {bs, ss, is};

    long long minSwaps = swaps[0];
    long long maxComparisons = comparisons[0];

    // Find least swaps and largest comparisons
    for (int i = 1; i < 3; i++) {

        if (swaps[i] < minSwaps)
            minSwaps = swaps[i];

        if (comparisons[i] > maxComparisons)
            maxComparisons = comparisons[i];
    }

    cout << "\n--- Conclusion ---\n";

    cout << "Algorithm(s) with least swaps: ";

    for (int i = 0; i < 3; i++) {
        if (swaps[i] == minSwaps)
            cout << algorithms[i] << "  ";
    }

    cout << "\nAlgorithm(s) with largest comparisons: ";

    for (int i = 0; i < 3; i++) {
        if (comparisons[i] == maxComparisons)
            cout << algorithms[i] << "  ";
    }

    cout << "\nInsertion Sort may be preferred for small "
         << "or nearly sorted lists." << endl;

    // Release dynamically allocated memory
    delete[] original;
    delete[] bubble;
    delete[] selection;
    delete[] insertion;

    return 0;
}
