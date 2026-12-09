#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    fstream ReadFile("data.txt");

    if (!ReadFile)
    {
        cout << "Error: Could not open the file." << endl;
        return 1;
    }

    int num = 0, count = 0, sum = 0;
    long long product = 1;
    while (count < 6 && ReadFile >> num)
    {
        sum += num;
        product *= num;
        count++;
    }

    double average = static_cast<double>(sum) / count;

    cout << "Sum: " << sum << endl;
    cout << "Average: " << average << endl;
    cout << "Product: " << product << endl;

    ReadFile.close();
    return 0;
}