#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Prints the contents of an existing text file to the console
bool PrintTextFile(const string& fileName)
{
    ifstream fin(fileName);
    if (!fin.is_open())
        return false;

    string line;
    cout << "\nContents of file \"" << fileName << "\":\n";
    while (getline(fin, line))
    {
        cout << line << '\n';
    }
    cout << endl;
    return true;
}

// Counts occurrences of adjacent characters ",-" in a single line
int CountCommaDashInLine(const string& line)
{
    int count = 0;
    for (size_t j = 0; j + 1 < line.length(); j++)
    {
        if (line[j] == ',' && line[j + 1] == '-')
            count++;
    }
    return count;
}

// Calculates total occurrences of ",-" in the text file; returns false if open fails
bool CountCommaDashInFile(const string& fileName, int& totalCount)
{
    ifstream fin(fileName);
    if (!fin.is_open())
        return false;

    totalCount = 0;
    string line;
    while (getline(fin, line))
    {
        totalCount += CountCommaDashInLine(line);
    }
    return true;
}

// Checks whether the file contains at least one pair of adjacent characters ",-"
bool HasCommaDashInFile(const string& fileName, bool& exists)
{
    int count = 0;
    if (!CountCommaDashInFile(fileName, count))
        return false;

    exists = (count > 0);
    return true;
}

#ifndef UNIT_TEST
int main()
{
    string fileName;
    cout << "Enter the name of an existing text file: ";
    getline(cin, fileName);

    if (fileName.empty())
    {
        cerr << "Error: file name cannot be empty.\n";
        return 1;
    }

    if (!PrintTextFile(fileName))
    {
        cerr << "Error: cannot open file \"" << fileName << "\".\n";
        return 1;
    }

    bool exists = false;
    int count = 0;

    if (!HasCommaDashInFile(fileName, exists) || !CountCommaDashInFile(fileName, count))
    {
        cerr << "Error: failed to read file.\n";
        return 1;
    }

    if (exists)
    {
        cout << "The file contains the character pair \",-\".\n";
        cout << "Total count: " << count << endl;
    }
    else
    {
        cout << "The file does not contain the character pair \",-\".\n";
    }

    return 0;
}
#endif