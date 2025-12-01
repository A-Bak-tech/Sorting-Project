// quick_sort.cpp - SIMPLIFIED VERSION
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <chrono>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace std::chrono;

// Simple random pivot
int partition(vector<int>& arr, int low, int high) {
    // Use middle element as pivot (simple)
    int pivot = arr[(low + high) / 2];
    int i = low - 1;
    int j = high + 1;
    
    while (true) {
        do {
            i++;
        } while (arr[i] < pivot);
        
        do {
            j--;
        } while (arr[j] > pivot);
        
        if (i >= j) return j;
        
        swap(arr[i], arr[j]);
    }
}

void quickSortRecursive(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortRecursive(arr, low, pi);
        quickSortRecursive(arr, pi + 1, high);
    }
}

void quickSort(vector<int>& arr) {
    if (arr.size() <= 1) return;
    // Seed random for different runs
    srand(time(0));
    quickSortRecursive(arr, 0, arr.size() - 1);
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
            cout << "Usage: quick_sort.exe <input_file>" << endl;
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
    quickSort(numbers);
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