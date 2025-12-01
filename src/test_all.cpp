// test_all.cpp
// Comprehensive test program for all sorting algorithms
// Measures execution time and validates results

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <chrono>
#include <string>
#include <algorithm>
#include <random>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// Function prototypes (would normally be in headers)
void insertionSort(vector<int>& arr);
void selectionSort(vector<int>& arr);
void quickSort(vector<int>& arr);
void mergeSort(vector<int>& arr);

// Actual implementations (included here for simplicity)
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
        }
    }
}

// Quick Sort implementation
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int randomInt(int min, int max) {
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

int partition(vector<int>& arr, int low, int high) {
    int pivotIdx = randomInt(low, high);
    swap(arr[pivotIdx], arr[high]);
    
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortRecursive(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortRecursive(arr, low, pi - 1);
        quickSortRecursive(arr, pi + 1, high);
    }
}

void quickSort(vector<int>& arr) {
    if (arr.size() <= 1) return;
    quickSortRecursive(arr, 0, arr.size() - 1);
}

// Merge Sort implementation
void merge(vector<int>& arr, int left, int mid, int right, vector<int>& temp) {
    int i = left, j = mid + 1, k = left;
    
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    
    for (int idx = left; idx <= right; idx++) {
        arr[idx] = temp[idx];
    }
}

void mergeSortRecursive(vector<int>& arr, int left, int right, vector<int>& temp) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortRecursive(arr, left, mid, temp);
        mergeSortRecursive(arr, mid + 1, right, temp);
        merge(arr, left, mid, right, temp);
    }
}

void mergeSort(vector<int>& arr) {
    if (arr.size() <= 1) return;
    vector<int> temp(arr.size());
    mergeSortRecursive(arr, 0, arr.size() - 1, temp);
}

// Helper functions
vector<int> readFromFile(const string& filename) {
    vector<int> numbers;
    ifstream inputFile(filename);
    
    if (!inputFile) {
        cerr << "Error opening: " << filename << endl;
        return numbers;
    }
    
    string line;
    while (getline(inputFile, line)) {
        stringstream ss(line);
        int num;
        while (ss >> num) {
            numbers.push_back(num);
        }
    }
    
    inputFile.close();
    return numbers;
}

bool isSorted(const vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i-1]) return false;
    }
    return true;
}

void runTest(const string& filename, const string& testName, ofstream& reportFile) {
    cout << "\n" << string(60, '=') << endl;
    cout << "Test: " << testName << endl;
    cout << "File: " << filename << endl;
    
    vector<int> original = readFromFile(filename);
    if (original.empty()) {
        cout << "ERROR: Could not read file or file is empty!" << endl;
        return;
    }
    
    cout << "Array size: " << original.size() << " elements" << endl;
    
    // Test Insertion Sort
    if (original.size() <= 10000) { // Skip for very large due to time
        vector<int> arr = original;
        auto start = high_resolution_clock::now();
        insertionSort(arr);
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(stop - start);
        
        cout << "Insertion Sort: " << setw(10) << duration.count() << " μs | ";
        cout << (isSorted(arr) ? "✓ Sorted" : "✗ Failed") << endl;
        
        reportFile << testName << "," << original.size() << ",Insertion," 
                   << duration.count() << "," << (isSorted(arr) ? "Yes" : "No") << endl;
    } else {
        cout << "Insertion Sort: Skipped (too large)" << endl;
    }
    
    // Test Selection Sort
    if (original.size() <= 10000) {
        vector<int> arr = original;
        auto start = high_resolution_clock::now();
        selectionSort(arr);
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(stop - start);
        
        cout << "Selection Sort: " << setw(10) << duration.count() << " μs | ";
        cout << (isSorted(arr) ? "✓ Sorted" : "✗ Failed") << endl;
        
        reportFile << testName << "," << original.size() << ",Selection," 
                   << duration.count() << "," << (isSorted(arr) ? "Yes" : "No") << endl;
    } else {
        cout << "Selection Sort: Skipped (too large)" << endl;
    }
    
    // Test Quick Sort
    try {
        vector<int> arr = original;
        auto start = high_resolution_clock::now();
        quickSort(arr);
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(stop - start);
        
        cout << "Quick Sort:     " << setw(10) << duration.count() << " μs | ";
        cout << (isSorted(arr) ? "✓ Sorted" : "✗ Failed") << endl;
        
        reportFile << testName << "," << original.size() << ",Quick," 
                   << duration.count() << "," << (isSorted(arr) ? "Yes" : "No") << endl;
    } catch (exception& e) {
        cout << "Quick Sort:     " << setw(10) << "CRASHED" << " | ";
        cout << "Error: " << e.what() << endl;
        
        reportFile << testName << "," << original.size() << ",Quick,CRASH," << e.what() << endl;
    }
    
    // Test Merge Sort
    try {
        vector<int> arr = original;
        auto start = high_resolution_clock::now();
        mergeSort(arr);
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(stop - start);
        
        cout << "Merge Sort:     " << setw(10) << duration.count() << " μs | ";
        cout << (isSorted(arr) ? "✓ Sorted" : "✗ Failed") << endl;
        
        reportFile << testName << "," << original.size() << ",Merge," 
                   << duration.count() << "," << (isSorted(arr) ? "Yes" : "No") << endl;
    } catch (exception& e) {
        cout << "Merge Sort:     " << setw(10) << "CRASHED" << " | ";
        cout << "Error: " << e.what() << endl;
        
        reportFile << testName << "," << original.size() << ",Merge,CRASH," << e.what() << endl;
    }
}

int main() {
    cout << "CS3323 Programming Project 3 - Sorting Algorithms Performance Test" << endl;
    cout << "==================================================================" << endl;
    
    // Create report file
    ofstream reportFile("performance_report.csv");
    reportFile << "Test Name,Size,Algorithm,Time (μs),Sorted Correctly" << endl;
    
    // List of test files
    vector<pair<string, string>> tests = {
        {"inputs/test.txt", "Small Test (9 elements)"},
        {"inputs/input1.txt", "Sorted 1-100"},
        {"inputs/input1_rev.txt", "Reverse 100-1"},
        {"inputs/input2.txt", "Sorted 1-1000"},
        {"inputs/input2_rev.txt", "Reverse 1000-1"},
        {"inputs/input3.txt", "Sorted 1-10000"},
        {"inputs/input3_rev.txt", "Reverse 10000-1"}
    };
    
    // Run all tests
    for (const auto& test : tests) {
        runTest(test.first, test.second, reportFile);
    }
    
    reportFile.close();
    
    cout << "\n" << string(60, '=') << endl;
    cout << "Testing complete!" << endl;
    cout << "Performance data saved to 'performance_report.csv'" << endl;
    cout << "\nInstructions for Report:" << endl;
    cout << "1. Open 'performance_report.csv' in Excel or similar" << endl;
    cout << "2. Create charts comparing algorithm performance" << endl;
    cout << "3. Analyze time complexity trends" << endl;
    cout << "4. Include observations in your report.docx" << endl;
    
    return 0;
}