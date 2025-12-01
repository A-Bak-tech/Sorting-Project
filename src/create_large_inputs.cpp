#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

void createFile(const string& filename, int n, bool reverse = false) {
    ofstream out(filename);
    if (!out) {
        cerr << "Error creating " << filename << endl;
        return;
    }
    
    if (reverse) {
        for (int i = n; i >= 1; i--) {
            out << i;
            if (i > 1) out << " ";
        }
    } else {
        for (int i = 1; i <= n; i++) {
            out << i;
            if (i < n) out << " ";
        }
    }
    out.close();
    cout << "Created " << filename << " (" << n << " numbers)" << endl;
}

int main() {
    cout << "Creating large input files for CS3323 Project 3..." << endl;
    
    // Create 10000 element files
    createFile("inputs/input3.txt", 10000, false);
    createFile("inputs/input3_rev.txt", 10000, true);
    
    // Also create 5000 element files as backup (in case 10000 causes issues)
    createFile("inputs/input_5000.txt", 5000, false);
    createFile("inputs/input_5000_rev.txt", 5000, true);
    
    cout << "\nDone! Now run test_all.exe again to get complete data." << endl;
    return 0;
}