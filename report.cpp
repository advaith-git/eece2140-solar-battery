/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: report.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
Report class: summary totals and hourly CSV output.
*/

#include <iostream>
#include <iomanip>
#include <fstream>
#include "report.h"

using namespace std;

// T7 and T9, Jailen: adds up each energy flow over every hour of a run
EnergyTotals Report::computeTotals(const vector<HourResult>& results) const
{
    EnergyTotals totals;

    totals.solar = 0.0;
    totals.demand = 0.0;
    totals.solarToHome = 0.0;
    totals.solarToBattery = 0.0;
    totals.solarToGrid = 0.0;
    totals.batteryToHome = 0.0;
    totals.gridToHome = 0.0;

    for (int h = 0; h < static_cast<int>(results.size()); h++)
    {
        totals.solar = totals.solar + results[h].solarKWh;
        totals.demand = totals.demand + results[h].demandKWh;
        totals.solarToHome = totals.solarToHome + results[h].solarToHome;
        totals.solarToBattery = totals.solarToBattery + results[h].solarToBattery;
        totals.solarToGrid = totals.solarToGrid + results[h].solarToGrid;
        totals.batteryToHome = totals.batteryToHome + results[h].batteryToHome;
        totals.gridToHome = totals.gridToHome + results[h].gridToHome;
    }

    return totals;
}

// T7, Jailen: prints the totals and the share of demand met by solar, battery, and grid
void Report::printSummary(const vector<HourResult>& results) const
{
    EnergyTotals totals;

    totals = computeTotals(results);

    cout << fixed << setprecision(2);
    cout << "Summary for " << results.size() << " hours" << endl;
    cout << "  Solar produced:     " << totals.solar << " kWh" << endl;
    cout << "  Home demand:        " << totals.demand << " kWh" << endl;
    cout << "  Solar to battery:   " << totals.solarToBattery << " kWh" << endl;
    cout << "  Solar sent to grid: " << totals.solarToGrid << " kWh" << endl;
    cout << "  Taken from grid:    " << totals.gridToHome << " kWh" << endl;

    if (totals.demand > 0.0)
    {
        cout << "Share of home demand met by:" << endl;
        cout << "  Solar:   " << totals.solarToHome / totals.demand * 100.0 << "%" << endl;
        cout << "  Battery: " << totals.batteryToHome / totals.demand * 100.0 << "%" << endl;
        cout << "  Grid:    " << totals.gridToHome / totals.demand * 100.0 << "%" << endl;
    }

    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}

// T8, Jailen: writes one row per hour to a CSV file, returns false if the file cannot be written
bool Report::writeHourlyCsv(const vector<HourResult>& results, const string& filename) const
{
    ofstream outFile;

    outFile.open(filename);

    if (!outFile)
    {
        return false;
    }

    outFile << "hour,solar_kwh,demand_kwh,solar_to_home,solar_to_battery,solar_to_grid,"
            << "battery_to_home,grid_to_home,battery_charge_kwh" << endl;
    outFile << fixed << setprecision(3);

    for (int h = 0; h < static_cast<int>(results.size()); h++)
    {
        outFile << results[h].hour << ","
                << results[h].solarKWh << ","
                << results[h].demandKWh << ","
                << results[h].solarToHome << ","
                << results[h].solarToBattery << ","
                << results[h].solarToGrid << ","
                << results[h].batteryToHome << ","
                << results[h].gridToHome << ","
                << results[h].batteryChargeKWh << endl;
    }

    return true;
}
