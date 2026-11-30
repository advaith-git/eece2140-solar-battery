/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: input_reader.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
CSV reading and input prompts.
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <cstdlib>
#include "input_reader.h"

using namespace std;

// T1 and T2, Advaith: true if the stream has nothing left but spaces
bool onlySpacesLeft(stringstream& stream)
{
    string extra;

    return !(stream >> extra);
}

// T1 and T2, Advaith: reads a two-column CSV file (hour,value) with one header line and checks every row
bool readHourlyCsv(const string& filename, vector<double>& values, string& errorMessage)
{
    ifstream inFile;
    string line;
    int lineNumber;
    int expectedHour;

    values.clear();
    inFile.open(filename);

    if (!inFile)
    {
        errorMessage = "Could not open file " + filename + ".";
        return false;
    }

    getline(inFile, line);
    lineNumber = 1;
    expectedHour = 0;

    while (getline(inFile, line))
    {
        lineNumber++;

        if (line.empty() || line == "\r")
        {
            continue;
        }

        stringstream lineStream(line);
        string hourText;
        string valueText;
        int hour;
        double value;

        if (!getline(lineStream, hourText, ',') || !getline(lineStream, valueText))
        {
            errorMessage = "Line " + to_string(lineNumber) + ": expected hour,value.";
            return false;
        }

        stringstream hourStream(hourText);
        stringstream valueStream(valueText);

        if (!(hourStream >> hour) || !(valueStream >> value)
            || !onlySpacesLeft(hourStream) || !onlySpacesLeft(valueStream))
        {
            errorMessage = "Line " + to_string(lineNumber) + ": missing or non-numeric value.";
            return false;
        }

        if (hour != expectedHour)
        {
            errorMessage = "Line " + to_string(lineNumber) + ": expected hour "
                           + to_string(expectedHour) + " but found " + to_string(hour) + ".";
            return false;
        }

        if (value < 0.0)
        {
            errorMessage = "Line " + to_string(lineNumber) + ": value cannot be negative.";
            return false;
        }

        values.push_back(value);
        expectedHour++;
    }

    if (static_cast<int>(values.size()) < HOURS_PER_DAY)
    {
        errorMessage = "File has " + to_string(values.size()) + " hours. At least 24 are needed.";
        values.clear();
        return false;
    }

    return true;
}

// T3, T4, T9, Advaith: prompts until the user enters a number between minValue and maxValue
double promptDouble(const string& prompt, double minValue, double maxValue)
{
    double value;

    while (true)
    {
        cout << prompt;

        if (cin >> value && value >= minValue && value <= maxValue)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        if (cin.eof())
        {
            cout << endl << "Input ended. Exiting." << endl;
            exit(0);
        }

        cout << "Please enter a number from " << minValue << " to " << maxValue << "." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// T1, T2, T8, Advaith: reads one line of text, exits cleanly if input has ended
string promptLine(const string& prompt)
{
    string text;

    cout << prompt;

    if (!getline(cin, text))
    {
        cout << endl << "Input ended. Exiting." << endl;
        exit(0);
    }

    return text;
}
