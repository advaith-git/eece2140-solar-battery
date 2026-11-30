/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: tests.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
Class tests run from menu option 10 (T10).
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdio>
#include "tests.h"
#include "solar_panel.h"
#include "battery.h"
#include "load_profile.h"
#include "energy_manager.h"
#include "report.h"
#include "input_reader.h"

using namespace std;

const double TEST_TOLERANCE = 0.001;

// T10, Jailen: true if two numbers are equal within the test tolerance
bool nearlyEqual(double a, double b)
{
    return fabs(a - b) < TEST_TOLERANCE;
}

// T10, Jailen: prints PASS or FAIL for one test and updates the counts
void check(bool passed, const string& name, int& passCount, int& testCount)
{
    testCount++;

    if (passed)
    {
        passCount++;
        cout << "  PASS  " << name << endl;
    }
    else
    {
        cout << "  FAIL  " << name << endl;
    }
}

// T10, Jailen: writes a small text file for the input reader tests
void writeTestFile(const string& filename, const string& contents)
{
    ofstream outFile;

    outFile.open(filename);
    outFile << contents;
}

// T10, Jailen: counts the lines in a file
int countLines(const string& filename)
{
    ifstream inFile;
    string line;
    int count;

    count = 0;
    inFile.open(filename);

    while (getline(inFile, line))
    {
        count++;
    }

    return count;
}

// T10, Jailen: runs every class test and prints how many passed
void taskRunTests()
{
    int passCount;
    int testCount;

    passCount = 0;
    testCount = 0;

    cout << "SolarPanel tests" << endl;
    {
        SolarPanel panel;
        vector<double> sun(HOURS_PER_DAY, 0.0);

        panel.setSize(10.0, 0.20);
        panel.setSunlight(sun);
        check(nearlyEqual(panel.energyAt(5), 0.0), "zero sunlight gives zero energy", passCount, testCount);

        sun[12] = 1000.0;
        panel.setSunlight(sun);
        check(nearlyEqual(panel.energyAt(12), 2.0), "1000 W/m^2 on 10 m^2 at 20% gives 2 kWh", passCount, testCount);

        sun[13] = 500.0;
        panel.setSunlight(sun);
        check(nearlyEqual(panel.totalEnergy(), 3.0), "total energy adds every hour", passCount, testCount);
    }

    cout << "Battery tests" << endl;
    {
        Battery battery;

        battery.setLimits(10.0, 10.0, 5.0);
        battery.charge(5.0);
        battery.charge(5.0);
        battery.charge(5.0);
        check(nearlyEqual(battery.getCharge(), 10.0), "charge stops at capacity", passCount, testCount);

        battery.discharge(5.0);
        battery.discharge(5.0);
        battery.discharge(5.0);
        check(nearlyEqual(battery.getCharge(), 1.0), "discharge stops at minimum charge", passCount, testCount);

        check(nearlyEqual(battery.charge(8.0), 5.0), "charge is limited by max rate", passCount, testCount);
    }

    cout << "LoadProfile tests" << endl;
    {
        LoadProfile load;
        vector<double> demand(HOURS_PER_DAY, 1.0);

        demand[18] = 2.5;
        load.setDemand(demand);
        check(nearlyEqual(load.demandAt(18), 2.5), "demandAt returns the stored value", passCount, testCount);
        check(nearlyEqual(load.totalDemand(), 25.5), "total demand adds every hour", passCount, testCount);
        check(nearlyEqual(load.demandAt(30), 0.0), "hour out of range returns 0", passCount, testCount);
    }

    cout << "EnergyManager tests" << endl;
    {
        SolarPanel panel;
        Battery battery;
        LoadProfile load;
        EnergyManager manager;
        vector<double> sun(HOURS_PER_DAY, 0.0);
        vector<double> demand(HOURS_PER_DAY, 0.0);
        vector<HourResult> results;

        // Hour 0: 6 kWh solar, 1 kWh demand. Hour 1: no solar, 7 kWh demand.
        panel.setSize(10.0, 1.0);
        sun[0] = 600.0;
        demand[0] = 1.0;
        demand[1] = 7.0;
        panel.setSunlight(sun);
        load.setDemand(demand);
        battery.setLimits(10.0, 0.0, 5.0);

        check(!manager.runSimulation(panel, battery, load, HOURS_PER_DAY * 7), "run refuses more hours than loaded", passCount, testCount);

        manager.runSimulation(panel, battery, load, HOURS_PER_DAY);
        results = manager.getResults();
        check(nearlyEqual(results[0].solarToBattery, 5.0) && nearlyEqual(results[0].solarToGrid, 0.0),
              "extra solar charges battery up to the rate limit", passCount, testCount);
        check(nearlyEqual(results[1].batteryToHome, 5.0) && nearlyEqual(results[1].gridToHome, 2.0),
              "shortfall uses battery first, then grid", passCount, testCount);
        check(manager.checkBalance(TEST_TOLERANCE), "energy in equals energy out every hour", passCount, testCount);
    }

    cout << "Report tests" << endl;
    {
        Report report;
        vector<HourResult> results(2);
        EnergyTotals totals;

        for (int h = 0; h < 2; h++)
        {
            results[h].hour = h;
            results[h].solarKWh = 3.0;
            results[h].demandKWh = 2.0;
            results[h].solarToHome = 2.0;
            results[h].solarToBattery = 1.0;
            results[h].solarToGrid = 0.0;
            results[h].batteryToHome = 0.0;
            results[h].gridToHome = 0.0;
            results[h].batteryChargeKWh = 1.0;
        }

        totals = report.computeTotals(results);
        check(nearlyEqual(totals.solar, 6.0) && nearlyEqual(totals.demand, 4.0), "totals add every hour", passCount, testCount);

        check(report.writeHourlyCsv(results, "test_output.csv") && countLines("test_output.csv") == 3,
              "CSV has a header and one row per hour", passCount, testCount);
        remove("test_output.csv");

        check(!report.writeHourlyCsv(results, "no_such_folder/out.csv"), "CSV to a missing folder is refused", passCount, testCount);
    }

    cout << "Input reader tests" << endl;
    {
        vector<double> values;
        string errorMessage;
        string goodFile;
        string textFile;

        goodFile = "hour,value\n";

        for (int h = 0; h < HOURS_PER_DAY; h++)
        {
            goodFile = goodFile + to_string(h) + ",1\n";
        }

        writeTestFile("test_input.csv", goodFile);
        check(readHourlyCsv("test_input.csv", values, errorMessage) && values.size() == 24,
              "valid 24-hour file loads", passCount, testCount);

        writeTestFile("test_input.csv", "hour,value\n0,1\n1,-5\n");
        check(!readHourlyCsv("test_input.csv", values, errorMessage), "negative value is rejected", passCount, testCount);

        textFile = "hour,value\n0,1\n1,12abc\n";

        for (int h = 2; h < HOURS_PER_DAY; h++)
        {
            textFile = textFile + to_string(h) + ",1\n";
        }

        writeTestFile("test_input.csv", textFile);
        check(!readHourlyCsv("test_input.csv", values, errorMessage), "number followed by text is rejected", passCount, testCount);
        remove("test_input.csv");
    }

    cout << passCount << " of " << testCount << " tests passed." << endl;
}
