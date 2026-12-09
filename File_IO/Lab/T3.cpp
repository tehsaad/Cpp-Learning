#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    cout << "Enter the name of the(____.txt):";
    string st;
    cin >> st;
    cout << endl;
    ifstream ReadFile(st + ".txt");

    while (!ReadFile.is_open())
    {
        cout << "404: File Not Found" << endl;
        cout << endl;
        return 1;
    }
    char pointer;
    int count = 0;

    while (ReadFile.get(pointer))
    {
        char ch = tolower(pointer);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
            count++;
    }
    ReadFile.close();

    cout << "The Number of Vowels in the File is: " << count << endl;
}