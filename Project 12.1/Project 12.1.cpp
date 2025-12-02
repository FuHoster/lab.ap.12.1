#include <iostream>
#include <fstream>
using namespace std;

// ---------------------------------------------------------
// Function to create a binary file with integers
// ---------------------------------------------------------
void createBinaryFile(const string& filename) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Error: cannot create file!\n";
        return;
    }

    int n;
    cout << "How many integers to write? ";
    cin >> n;

    cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        fout.write(reinterpret_cast<char*>(&value), sizeof(int));
    }

    fout.close();
    cout << "File created successfully!\n";
}

// ---------------------------------------------------------
// Function to find the maximum odd and minimum even numbers
// ---------------------------------------------------------
void findValues(const string& filename, int& maxOdd, int& minEven) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Error: cannot open file!\n";
        return;
    }

    bool foundOdd = false;
    bool foundEven = false;

    int value;
    while (fin.read(reinterpret_cast<char*>(&value), sizeof(int))) {
        if (value % 2 != 0) { // odd
            if (!foundOdd || value > maxOdd) {
                maxOdd = value;
                foundOdd = true;
            }
        }
        else { // even
            if (!foundEven || value < minEven) {
                minEven = value;
                foundEven = true;
            }
        }
    }

    fin.close();

    if (!foundOdd)  cout << "No odd numbers in the file!\n";
    if (!foundEven) cout << "No even numbers in the file!\n";
}

// ---------------------------------------------------------
// Write the results to another binary file
// ---------------------------------------------------------
void writeResultFile(const string& filename, int maxOdd, int minEven) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Error: cannot create result file!\n";
        return;
    }

    fout.write(reinterpret_cast<char*>(&maxOdd), sizeof(int));
    fout.write(reinterpret_cast<char*>(&minEven), sizeof(int));

    fout.close();
    cout << "Results written successfully!\n";
}

// ---------------------------------------------------------
// Print binary file content
// ---------------------------------------------------------
void printBinaryFile(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Error: cannot open file!\n";
        return;
    }

    cout << "\nFile content (" << filename << "):\n";

    int value;
    while (fin.read(reinterpret_cast<char*>(&value), sizeof(int))) {
        cout << value << " ";
    }
    cout << endl;

    fin.close();
}

// ---------------------------------------------------------
// Menu
// ---------------------------------------------------------
int menu() {
    cout << "\n========== M E N U ==========\n";
    cout << "1. Create a binary file with integers\n";
    cout << "2. Process file and create result file\n";
    cout << "3. Show result file content\n";
    cout << "0. Exit\n";
    cout << "Your choice: ";

    int m;
    cin >> m;
    return m;
}

// ---------------------------------------------------------
// Main
// ---------------------------------------------------------
int main() {
    string inputFile, outputFile;
    int choice;

    do {
        choice = menu();

        switch (choice) {
        case 1:
            cout << "Enter file name to create: ";
            cin >> inputFile;
            createBinaryFile(inputFile);
            break;

        case 2: {
            cout << "Enter input file name: ";
            cin >> inputFile;
            cout << "Enter output file name: ";
            cin >> outputFile;

            int maxOdd = 0, minEven = 0;
            findValues(inputFile, maxOdd, minEven);
            writeResultFile(outputFile, maxOdd, minEven);
        } break;

        case 3:
            cout << "Enter result file name: ";
            cin >> outputFile;
            printBinaryFile(outputFile);
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid option!\n";
        }

    } while (choice != 0);

    return 0;
}
