// merge_sort.cpp - SIMPLIFIED VERSION
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <chrono>

using namespace std;
using namespace std::chrono;

void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    vector<int> leftArr(n1);
    vector<int> rightArr(n2);
    
    for (int i = 0; i < n1; i++) {
        leftArr[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++) {
        rightArr[j] = arr[mid + 1 + j];
    }
    
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

void mergeSortRecursive(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        mergeSortRecursive(arr, left, mid);
        mergeSortRecursive(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void mergeSort(vector<int>& arr) {
    mergeSortRecursive(arr, 0, arr.size() - 1);
}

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

int main() {
    string filename = "inputs/test.txt";
    
    vector<int> numbers = readFromFile(filename);
    
    if (numbers.empty()) {
        cout << "No numbers found. Trying other locations..." << endl;
        vector<string> possiblePaths = {
            "test.txt",
            "inputs/test.txt",
            "../inputs/test.txt"
        };
        
        for (const auto& path : possiblePaths) {
            numbers = readFromFile(path);
            if (!numbers.empty()) {
                filename = path;
                break;
            }
        }
        
        if (numbers.empty()) {
            cout << "Usage: merge_sort.exe <input_file>" << endl;
            cout << "Or place 'test.txt' in project folder" << endl;
            return 1;
        }
    }
    
    cout << "Array size: " << numbers.size() << " elements" << endl;
    
    if (numbers.size() <= 20) {
        cout << "Original: ";
        for (int num : numbers) cout << num << " ";
        cout << endl;
    }
    
    auto start = high_resolution_clock::now();
    mergeSort(numbers);
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    
    cout << "\nSorting completed!" << endl;
    cout << "Time: " << duration.count() << " microseconds" << endl;
    cout << "Time: " << duration.count() / 1000.0 << " milliseconds" << endl;
    
    // Verify sorting
    bool sorted = true;
    for (size_t i = 1; i < numbers.size(); i++) {
        if (numbers[i] < numbers[i-1]) {
            sorted = false;
            break;
        }
    }
    cout << "Correctly sorted: " << (sorted ? "Yes" : "No") << endl;
    
    if (numbers.size() <= 20) {
        cout << "Sorted: ";
        for (int num : numbers) cout << num << " ";
        cout << endl;
    }
    
    return 0;
}