#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

enum Grade
{
    A,
    B,
    C,
    D,
    F
};

struct Student
{
    int id;
    string name;
    int programming;
    int mathematics;
    int english;
    int total;
    float average;
    Grade grade;
};

char gradeLetter(Grade g);
const char *gradeDescription(Grade g);
bool parseGrade(char c, Grade &g);
int readInt(const string &prompt);
bool isValidMark(int m);
int readMark(const string &subject);
const Student *findById(const Student *arr, int count, int id);
void calculateResult(Student *ptr);
void inputStudents(Student *arr, int n);
void printHeader();
void printRow(const Student *p);
void displayAll(const Student *arr, int n);
const Student *findHighest(const Student *arr, int n);
const Student *findLowest(const Student *arr, int n);
float classAverage(const Student *arr, int n);
float secondHighestDistinct(const Student *arr, int n);
void countGrades(const Student *arr, int n, int *counts);
void swapStudents(Student *a, Student *b);
void reverseRecords(Student *arr, int n);
void searchById(const Student *arr, int n);
void displayByGrade(const Student *arr, int n, Grade g);
void showHighestAndLowest(const Student *arr, int n);
void showGradeStatistics(const Student *arr, int n);
void printMenu();

int main()
{
    cout << fixed << setprecision(2);
    const int SIZE = 10;
    Student records[SIZE];

    inputStudents(records, SIZE);

    int choice;
    do
    {
        printMenu();
        choice = readInt("Enter your choice: ");
        // The switch that dispatches each menu option is omitted here since this is a prototype-focused version.
    } while (choice != 7);

    return 0;
}

char gradeLetter(Grade g)
{
    switch (g)
    {
    case A:
        return 'A';
    case B:
        return 'B';
    case C:
        return 'C';
    case D:
        return 'D';
    case F:
        return 'F';
    }
    return '?';
}

// Returns a description for display. Each string is a literal, so it lives for the whole program.
const char *gradeDescription(Grade g)
{
    switch (g)
    {
    case A:
        return "A - Excellent (85-100)";
    case B:
        return "B - Very Good (75-84.99)";
    case C:
        return "C - Good (65-74.99)";
    case D:
        return "D - Satisfactory (50-64.99)";
    case F:
        return "F - Fail (below 50)";
    }
    return "Unknown";
}

// Converts a letter to a Grade. Returns false for anything other than A-F, so the caller can reject it.
bool parseGrade(char c, Grade &g)
{
    switch (toupper(static_cast<unsigned char>(c)))
    {
    case 'A':
        g = A;
        return true;
    case 'B':
        g = B;
        return true;
    case 'C':
        g = C;
        return true;
    case 'D':
        g = D;
        return true;
    case 'F':
        g = F;
        return true;
    default:
        return false;
    }
}

// Reads an integer and keeps asking until the input is a valid whole number.
// On failure, cin is put back into a usable state and the bad line is discarded.
int readInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(10000, '\n'); // Clear the rest of the line so the next getline starts fresh.
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Invalid input. Please enter a whole number.\n";
    }
}

bool isValidMark(int m)
{
    return m >= 0 && m <= 100;
}

int readMark(const string &subject)
{
    while (true)
    {
        int m = readInt("  " + subject + " marks (0-100): ");
        if (isValidMark(m))
            return m;
        cout << "  Marks must be between 0 and 100.\n";
    }
}

// Searches the first count students for the given ID. Returns a pointer to the match, or nullptr if none.
const Student *findById(const Student *arr, int count, int id)
{
    for (const Student *p = arr; p < arr + count; ++p)
    {
        if (p->id == id)
            return p;
    }
    return nullptr;
}

// Fills in total, average, and grade from the three marks.
// Average is computed as float to keep the decimal part. The >= checks cover the gaps in the grade table,
// so an average like 84.5 falls into the next lower band instead of being left unassigned.
void calculateResult(Student *ptr)
{
    ptr->total = ptr->programming + ptr->mathematics + ptr->english;
    ptr->average = ptr->total / 3.0f;

    if (ptr->average >= 85)
        ptr->grade = A;
    else if (ptr->average >= 75)
        ptr->grade = B;
    else if (ptr->average >= 65)
        ptr->grade = C;
    else if (ptr->average >= 50)
        ptr->grade = D;
    else
        ptr->grade = F;
}

// Reads n students. The ID check uses k (students already entered) so it only compares against filled records.
void inputStudents(Student *arr, int n)
{
    int k = 0;
    // Walks through the records one student at a time using a pointer.
    // p starts at the first student, and the loop stops once p passes the last one (arr + n).
    // Each pass moves p to the next Student, and k counts how many students have been entered so far
    for (Student *p = arr; p < arr + n; ++p, ++k)
    {
        cout << "\nEnter details for student " << (k + 1) << ":\n";

        int id;
        while (true)
        {
            id = readInt("  Student ID: ");
            if (id <= 0)
            {
                cout << "  ID must be a positive number.\n";
            }
            else if (findById(arr, k, id) != nullptr)
            {
                cout << "  That ID is already used. Enter a different ID.\n";
            }
            else
            {
                break;
            }
        }
        p->id = id;

        cout << "  Name: ";
        getline(cin, p->name);
        while (p->name.empty())
        { // Reject blank names.
            cout << "  Name cannot be empty. Name: ";
            getline(cin, p->name);
        }

        p->programming = readMark("Programming");
        p->mathematics = readMark("Mathematics");
        p->english = readMark("English");

        calculateResult(p);
    }
}

void printHeader()
{
    cout << left << setw(8) << "ID" << setw(18) << "Name"
         << setw(13) << "Programming" << setw(13) << "Mathematics"
         << setw(10) << "English" << setw(9) << "Total"
         << setw(10) << "Average" << "Grade\n";
    cout << string(81, '-') << "\n";
}

void printRow(const Student *p)
{
    cout << left << setw(8) << p->id << setw(18) << p->name
         << setw(13) << p->programming << setw(13) << p->mathematics
         << setw(10) << p->english << setw(9) << p->total
         << setw(10) << p->average << gradeLetter(p->grade) << "\n";
}

void displayAll(const Student *arr, int n)
{
    printHeader();
    for (const Student *p = arr; p < arr + n; ++p)
    {
        printRow(p);
    }
}

// Returns a pointer to the first student with the highest average, or nullptr if n is 0.
// Ties are not replaced (the comparison is strict), so the earliest match wins.
const Student *findHighest(const Student *arr, int n)
{
    if (n <= 0)
        return nullptr;
    const Student *best = arr;
    for (const Student *p = arr + 1; p < arr + n; ++p)
    {
        if (p->average > best->average)
            best = p;
    }
    return best;
}

const Student *findLowest(const Student *arr, int n)
{
    if (n <= 0)
        return nullptr;
    const Student *worst = arr;
    for (const Student *p = arr + 1; p < arr + n; ++p)
    {
        if (p->average < worst->average)
            worst = p;
    }
    return worst;
}

float classAverage(const Student *arr, int n)
{
    if (n <= 0)
        return 0;
    float sum = 0;
    for (const Student *p = arr; p < arr + n; ++p)
        sum += p->average;
    return sum / n;
}

// Returns the largest average that is strictly below the top average, so repeated top scores are skipped.
// Returns -1 when every student has the same average, since no second value exists.
float secondHighestDistinct(const Student *arr, int n)
{
    const Student *top = findHighest(arr, n);
    if (top == nullptr)
        return -1;

    float topValue = top->average;
    bool found = false;
    float second = 0;
    for (const Student *p = arr; p < arr + n; ++p)
    {
        if (p->average < topValue && (!found || p->average > second))
        {
            second = p->average;
            found = true;
        }
    }
    return found ? second : -1;
}

// counts is indexed by the enum value (A=0 ... F=4), so no extra mapping is needed.
void countGrades(const Student *arr, int n, int *counts)
{
    for (const Student *p = arr; p < arr + n; ++p)
    {
        counts[p->grade]++;
    }
}

// Swaps whole records by value, so every field moves together.
void swapStudents(Student *a, Student *b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

// Reverses the array in place by swapping from both ends toward the middle.
// For odd n, the middle element stays where it is.
void reverseRecords(Student *arr, int n)
{
    Student *left = arr;
    Student *right = arr + n - 1;
    while (left < right)
    {
        swapStudents(left, right);
        ++left;
        --right;
    }
}

void searchById(const Student *arr, int n)
{
    int id = readInt("Enter Student ID to search: ");
    const Student *p = findById(arr, n, id);
    if (p != nullptr)
    {
        printHeader();
        printRow(p);
    }
    else
    {
        cout << "No student found with ID " << id << ".\n";
    }
}

// Prints every student with grade g. The any flag tells us whether to print the "none found" message.
void displayByGrade(const Student *arr, int n, Grade g)
{
    bool any = false;
    printHeader();
    for (const Student *p = arr; p < arr + n; ++p)
    {
        if (p->grade == g)
        {
            printRow(p);
            any = true;
        }
    }
    if (!any)
        cout << "No students in grade " << gradeDescription(g) << ".\n";
}

// Shows the top and bottom averages. Ties are printed in full. Equality comparisons on floats are safe here
// because each value is copied from the same stored average, not recalculated.
void showHighestAndLowest(const Student *arr, int n)
{
    if (n <= 0)
        return;

    float top = findHighest(arr, n)->average;
    cout << "\nHighest average (" << top << "):\n";
    printHeader();
    for (const Student *p = arr; p < arr + n; ++p)
    {
        if (p->average == top)
            printRow(p);
    }

    float bottom = findLowest(arr, n)->average;
    cout << "\nLowest average (" << bottom << "):\n";
    printHeader();
    for (const Student *p = arr; p < arr + n; ++p)
    {
        if (p->average == bottom)
            printRow(p);
    }

    float second = secondHighestDistinct(arr, n);
    if (second < 0)
    {
        cout << "\nNo second-highest distinct average exists.\n";
    }
    else
    {
        cout << "\nSecond-highest distinct average (" << second << "):\n";
        printHeader();
        for (const Student *p = arr; p < arr + n; ++p)
        {
            if (p->average == second)
                printRow(p);
        }
    }
}

void showGradeStatistics(const Student *arr, int n)
{
    int counts[5] = {0, 0, 0, 0, 0};
    countGrades(arr, n, counts);

    cout << "\nStudents per grade:\n";
    for (int g = A; g <= F; ++g)
    {
        cout << "  " << gradeDescription(static_cast<Grade>(g))
             << ": " << counts[g] << "\n";
    }

    float avg = classAverage(arr, n);
    cout << "\nClass average: " << avg << "\n";

    cout << "\nStudents above the class average:\n";
    printHeader();
    for (const Student *p = arr; p < arr + n; ++p)
    {
        if (p->average > avg)
            printRow(p);
    }
}

void printMenu()
{
    cout << "\n===== Result Management Menu =====\n"
         << "1. Display all student records\n"
         << "2. Search for a student by ID\n"
         << "3. Display students of a selected grade\n"
         << "4. Display highest and lowest performing students\n"
         << "5. Display grade-wise statistics\n"
         << "6. Reverse the student record order\n"
         << "7. Exit\n";
}
