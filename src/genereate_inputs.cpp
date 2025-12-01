// generate_inputs.cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;

void generateFile(const string& folder, const string& filename, int n, bool reverse = false) {
    string fullPath = folder + "/" + filename;
    ofstream outFile(fullPath);
    
    if (!outFile) {
        cerr << "Error creating file: " << fullPath << endl;
        return;
    }
    
    if (reverse) {
        for (int i = n; i >= 1; i--) {
            outFile << i;
            if (i > 1) outFile << " ";
        }
    } else {
        for (int i = 1; i <= n; i++) {
            outFile << i;
            if (i < n) outFile << " ";
        }
    }
    
    outFile.close();
    cout << "Generated: " << fullPath << " (" << n << " numbers)" << endl;
}

int main() {
    cout << "Generating test files for CS3323 Project 3..." << endl;
    cout << "===========================================" << endl;
    
    // Create inputs directory if it doesn't exist
    system("mkdir inputs 2>nul");
    
    // Generate test.txt (example from assignment)
    ofstream testFile("inputs/test.txt");
    testFile << "10 3 92 43 1 20 39 45 98";
    testFile.close();
    cout << "Generated: inputs/test.txt (9 numbers from example)" << endl;
    
    // Generate all required test files
    generateFile("inputs", "input1.txt", 100, false);
    generateFile("inputs", "input1_rev.txt", 100, true);
    generateFile("inputs", "input2.txt", 1000, false);
    generateFile("inputs", "input2_rev.txt", 1000, true);
    generateFile("inputs", "input3.txt", 10000, false);
    generateFile("inputs", "input3_rev.txt", 10000, true);
    
    cout << "\n===========================================" << endl;
    cout << "All input files generated successfully!" << endl;
    cout << "\nFiles created:" << endl;
    cout << "1. test.txt - Example from assignment" << endl;
    cout << "2. input1.txt - 1 to 100 sorted" << endl;
    cout << "3. input1_rev.txt - 100 to 1 reversed" << endl;
    cout << "4. input2.txt - 1 to 1000 sorted" << endl;
    cout << "5. input2_rev.txt - 1000 to 1 reversed" << endl;
    cout << "6. input3.txt - 1 to 10000 sorted" << endl;
    cout << "7. input3_rev.txt - 10000 to 1 reversed" << endl;
    
    return 0;
}