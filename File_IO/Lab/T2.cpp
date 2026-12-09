#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    string filename = "data.txt";
    ifstream inFile(filename);

    if (!inFile.is_open())
    {
        cout << "Error: File '" << filename << "' does not exist." << endl;
        return 1;
    }

    char ch;
    int count = 0;

    while (inFile.get(ch))
    {
        count++;
    }
    inFile.close();

    // Step 2: Open the same file in append mode
    ofstream outFile(filename, ios::app);

    if (!outFile.is_open())
    {
        cout << "Error: Could not open file for appending." << endl;
        return 1;
    }

    // Append the total character count
    outFile << "\nTotal characters: " << count << endl;
    outFile.close();

    cout << "Successfully counted " << count << " characters and appended to " << filename << "." << endl;

    return 0;
}
