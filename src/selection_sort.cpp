// selection_sort.cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <chrono>

using namespace std;
using namespace std::chrono;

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
        // Try other possible locations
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
            cout << "Usage: selection_sort.exe <input_file>" << endl;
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
    selectionSort(numbers);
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