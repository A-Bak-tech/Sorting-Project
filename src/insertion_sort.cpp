// insertion_sort.cpp
// Name: Alyssa Baker
// CS3323 Programming Project 3 - Part 1
// Insertion Sort Implementation
// IDE: VS Code on Windows 11
// Compiler: g++ (MinGW)

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <chrono>

using namespace std;
using namespace std::chrono;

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

vector<int> readFromFile(const string& filename) {
    vector<int> numbers;
    ifstream inputFile(filename);
    
    if (!inputFile) {
        cerr << "Error: Cannot open file '" << filename << "'" << endl;
        cerr << "Place input files in the 'inputs' folder or project root" << endl;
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

int main(int argc, char* argv[]) {
    string filename;
    
    // Check command line argument
    if (argc > 1) {
        filename = argv[1];
    } else {
        // Try different possible locations
        vector<string> possiblePaths = {
            "input.txt",
            "inputs/input.txt",
            "../inputs/input.txt"
        };
        
        for (const auto& path : possiblePaths) {
            ifstream testFile(path);
            if (testFile) {
                filename = path;
                testFile.close();
                break;
            }
        }
        
        if (filename.empty()) {
            cout << "Usage: insertion_sort.exe <input_file>" << endl;
            cout << "Or place 'input.txt' in project folder" << endl;
            return 1;
        }
    }
    
    vector<int> numbers = readFromFile(filename);
    
    if (numbers.empty()) {
        cout << "No numbers found in file or file is empty." << endl;
        return 1;
    }
    
    cout << "Array size: " << numbers.size() << " elements" << endl;
    
    // Copy for display (limit display for large arrays)
    vector<int> numbers_copy = numbers;
    if (numbers.size() <= 20) {
        cout << "Original: ";
        for (int num : numbers) cout << num << " ";
        cout << endl;
    }
    
    auto start = high_resolution_clock::now();
    insertionSort(numbers);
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