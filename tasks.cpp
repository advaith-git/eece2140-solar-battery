/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: tasks.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
One function per menu option (T1 to T9).
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "tasks.h"
#include "input_reader.h"

using namespace std;

const double BALANCE_TOLERANCE = 0.001;

// T5 and T6, Advaith and Jailen: prints whether every hour of the last run balanced
void printBalanceCheck(const EnergyManager& manager)
{
    if (manager.checkBalance(BALANCE_TOLERANCE))
    {
        cout << "Energy balance check: passed for every hour." << endl;
    }
    else
    {
        cout << "Energy balance check: FAILED. Energy in and out do not match." << endl;
    }
}

// T1, Advaith: loads and checks a sunlight CSV file
void taskLoadSunlight(SimulationState& state)
{
    string filename;
    string errorMessage;
    vector<double> values;

    filename = promptLine("Enter sunlight CSV file (example: data/sunlight_sunny.csv): ");

    if (!readHourlyCsv(filename, values, errorMessage))
    {
        cout << "Error: " << errorMessage << endl;
        return;
    }

    state.panel.setSunlight(values);
    state.manager.clear();
    cout << "Loaded " << values.size() << " hours of sunlight data." << endl;
}

// T2, Advaith: loads and checks a demand CSV file
void taskLoadDemand(SimulationState& state)
{
    string filename;
    string errorMessage;
    vector<double> values;

    filename = promptLine("Enter demand CSV file (example: data/demand_typical.csv): ");

    if (!readHourlyCsv(filename, values, errorMessage))
    {
        cout << "Error: " << errorMessage << endl;
        return;
    }

    state.load.setDemand(values);
    state.manager.clear();
    cout << "Loaded " << values.size() << " hours of demand data, "
         << state.load.totalDemand() << " kWh total." << endl;
}

// T3, Advaith: sets panel size and efficiency, prints hourly output and the total
void taskSetupPanel(SimulationState& state)
{
    double area;
    double efficiencyPercent;

    area = promptDouble("Enter panel area in m^2 (1 to 200): ", 1.0, 200.0);

    efficiencyPercent = promptDouble("Enter panel efficiency in % (5 to 30): ", 5.0, 30.0);

    state.panel.setSize(area, efficiencyPercent / 100.0);
    state.manager.clear();
    state.panel.print();

    if (state.panel.getHours() == 0)
    {
        cout << "Load sunlight data (option 1) to see hourly output." << endl;
        return;
    }

    cout << fixed << setprecision(3);
    cout << setw(6) << "Hour" << setw(14) << "Output (kWh)" << endl;

    for (int h = 0; h < state.panel.getHours() && h < HOURS_PER_DAY; h++)
    {
        cout << setw(6) << h << setw(14) << state.panel.energyAt(h) << endl;
    }

    cout << "Total for all loaded hours: " << state.panel.totalEnergy() << " kWh" << endl;
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}

// T4, Jailen: sets battery capacity, minimum charge, and rate limit
void taskSetupBattery(SimulationState& state)
{
    double capacity;
    double minPercent;
    double maxRate;

    capacity = promptDouble("Enter battery capacity in kWh (1 to 100): ", 1.0, 100.0);

    minPercent = promptDouble("Enter minimum charge in % (0 to 50): ", 0.0, 50.0);

    maxRate = promptDouble("Enter max charge/discharge rate in kW (0.5 to 50): ", 0.5, 50.0);

    state.battery.setLimits(capacity, minPercent, maxRate);
    state.manager.clear();
    state.battery.print();
}

// T5, Advaith and Jailen: runs 24 hours and prints where the energy went each hour
void taskRun24Hour(SimulationState& state)
{
    vector<HourResult> results;

    if (!state.manager.runSimulation(state.panel, state.battery, state.load, HOURS_PER_DAY))
    {
        cout << "Load sunlight data (option 1) and demand data (option 2) first." << endl;
        return;
    }

    results = state.manager.getResults();

    cout << "All values in kWh." << endl;
    cout << fixed << setprecision(3);
    cout << setw(5) << "Hour" << setw(8) << "Solar" << setw(8) << "Demand"
         << setw(9) << "Sol>Home" << setw(9) << "Sol>Bat" << setw(9) << "Sol>Grid"
         << setw(9) << "Bat>Home" << setw(10) << "Grid>Home" << setw(9) << "Battery" << endl;

    for (int h = 0; h < static_cast<int>(results.size()); h++)
    {
        cout << setw(5) << results[h].hour
             << setw(8) << results[h].solarKWh
             << setw(8) << results[h].demandKWh
             << setw(9) << results[h].solarToHome
             << setw(9) << results[h].solarToBattery
             << setw(9) << results[h].solarToGrid
             << setw(9) << results[h].batteryToHome
             << setw(10) << results[h].gridToHome
             << setw(9) << results[h].batteryChargeKWh << endl;
    }

    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    printBalanceCheck(state.manager);
}

// T6, Advaith: runs 168 hours and prints the totals for each day
void taskRun7Day(SimulationState& state)
{
    vector<HourResult> results;

    if (!state.manager.runSimulation(state.panel, state.battery, state.load, HOURS_PER_WEEK))
    {
        cout << "The 7-day run needs 168 hours of sunlight and demand data." << endl;
        cout << "Load data/sunlight_week.csv (option 1) and data/demand_week.csv (option 2)." << endl;
        return;
    }

    results = state.manager.getResults();

    cout << "Daily totals in kWh." << endl;
    cout << fixed << setprecision(2);
    cout << setw(4) << "Day" << setw(9) << "Solar" << setw(9) << "Demand"
         << setw(10) << "Bat>Home" << setw(11) << "Grid>Home" << setw(10) << "Sol>Grid" << endl;

    for (int day = 0; day < 7; day++)
    {
        double solar;
        double demand;
        double fromBattery;
        double fromGrid;
        double toGrid;

        solar = 0.0;
        demand = 0.0;
        fromBattery = 0.0;
        fromGrid = 0.0;
        toGrid = 0.0;

        for (int h = day * HOURS_PER_DAY; h < (day + 1) * HOURS_PER_DAY; h++)
        {
            solar = solar + results[h].solarKWh;
            demand = demand + results[h].demandKWh;
            fromBattery = fromBattery + results[h].batteryToHome;
            fromGrid = fromGrid + results[h].gridToHome;
            toGrid = toGrid + results[h].solarToGrid;
        }

        cout << setw(4) << day + 1 << setw(9) << solar << setw(9) << demand
             << setw(10) << fromBattery << setw(11) << fromGrid << setw(10) << toGrid << endl;
    }

    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    printBalanceCheck(state.manager);
}

// T7, Jailen: prints the summary of the last run
void taskPrintSummary(SimulationState& state)
{
    if (state.manager.getResults().empty())
    {
        cout << "Run a simulation first (option 5 or 6)." << endl;
        return;
    }

    state.report.printSummary(state.manager.getResults());
}

// T8, Jailen: saves the hourly results of the last run to a CSV file
void taskSaveResults(SimulationState& state)
{
    string filename;

    if (state.manager.getResults().empty())
    {
        cout << "Run a simulation first (option 5 or 6)." << endl;
        return;
    }

    filename = promptLine("Enter output file name (press Enter for results.csv): ");

    if (filename.empty())
    {
        filename = "results.csv";
    }

    if (!state.report.writeHourlyCsv(state.manager.getResults(), filename))
    {
        cout << "Error: could not write " << filename << ". Check that the folder exists." << endl;
        return;
    }

    cout << "Saved " << state.manager.getResults().size() << " hours to " << filename << endl;
}

// T9, Advaith and Jailen: runs the same inputs with two battery sizes and compares them
void taskCompareBatteries(SimulationState& state)
{
    double capacityA;
    double capacityB;
    double minPercent;
    double maxRate;
    int hours;

    if (state.panel.getHours() >= HOURS_PER_WEEK && state.load.getHours() >= HOURS_PER_WEEK)
    {
        hours = HOURS_PER_WEEK;
    }
    else if (state.panel.getHours() >= HOURS_PER_DAY && state.load.getHours() >= HOURS_PER_DAY)
    {
        hours = HOURS_PER_DAY;
    }
    else
    {
        cout << "Load sunlight data (option 1) and demand data (option 2) first." << endl;
        return;
    }

    capacityA = promptDouble("Enter first battery capacity in kWh (1 to 100): ", 1.0, 100.0);

    capacityB = promptDouble("Enter second battery capacity in kWh (1 to 100): ", 1.0, 100.0);

    if (capacityA == capacityB)
    {
        cout << "The two capacities must be different." << endl;
        return;
    }

    minPercent = state.battery.getMinPercent();
    maxRate = state.battery.getMaxRate();

    cout << "Comparing over " << hours << " hours, using the minimum charge and rate from option 4." << endl;
    cout << fixed << setprecision(2);
    cout << setw(10) << "Capacity" << setw(10) << "Sol>Bat" << setw(10) << "Bat>Home"
         << setw(11) << "Grid>Home" << setw(10) << "Sol>Grid" << setw(12) << "Grid share" << endl;

    for (int i = 0; i < 2; i++)
    {
        Battery testBattery;
        EnergyManager testManager;
        EnergyTotals totals;
        double capacity;
        double gridShare;

        if (i == 0)
        {
            capacity = capacityA;
        }
        else
        {
            capacity = capacityB;
        }

        testBattery.setLimits(capacity, minPercent, maxRate);
        testManager.runSimulation(state.panel, testBattery, state.load, hours);
        totals = state.report.computeTotals(testManager.getResults());

        gridShare = 0.0;

        if (totals.demand > 0.0)
        {
            gridShare = totals.gridToHome / totals.demand * 100.0;
        }

        cout << setw(10) << capacity << setw(10) << totals.solarToBattery
             << setw(10) << totals.batteryToHome << setw(11) << totals.gridToHome
             << setw(10) << totals.solarToGrid << setw(11) << gridShare << "%" << endl;
    }

    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}
