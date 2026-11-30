/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: energy_manager.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
HourResult struct and EnergyManager class: hour-by-hour energy routing.
*/

#include "energy_manager.h"

using namespace std;

// T5, Advaith and Jailen: routes the energy for each hour in the order from the project plan
bool EnergyManager::runSimulation(const SolarPanel& panel, Battery& battery,
                                  const LoadProfile& load, int hours)
{
    results.clear();

    if (hours <= 0 || panel.getHours() < hours || load.getHours() < hours)
    {
        return false;
    }

    battery.reset();

    for (int h = 0; h < hours; h++)
    {
        HourResult result;
        double extra;
        double shortfall;

        result.hour = h;
        result.solarKWh = panel.energyAt(h);
        result.demandKWh = load.demandAt(h);
        result.solarToHome = 0.0;
        result.solarToBattery = 0.0;
        result.solarToGrid = 0.0;
        result.batteryToHome = 0.0;
        result.gridToHome = 0.0;

        if (result.solarKWh >= result.demandKWh)
        {
            // Step 1: solar covers the home
            result.solarToHome = result.demandKWh;

            // Step 2: extra solar charges the battery
            extra = result.solarKWh - result.demandKWh;
            result.solarToBattery = battery.charge(extra);

            // Step 3: anything left goes to the grid
            result.solarToGrid = extra - result.solarToBattery;
        }
        else
        {
            // Solar covers part of the home
            result.solarToHome = result.solarKWh;
            shortfall = result.demandKWh - result.solarKWh;

            // Step 4: the battery covers as much of the gap as it can
            result.batteryToHome = battery.discharge(shortfall);

            // Step 5: the grid covers the rest
            result.gridToHome = shortfall - result.batteryToHome;
        }

        // Step 6: save the hour with the battery charge at the end of the hour
        result.batteryChargeKWh = battery.getCharge();
        results.push_back(result);
    }

    return true;
}

// T5, Advaith and Jailen: results of the last run
const vector<HourResult>& EnergyManager::getResults() const
{
    return results;
}

// T5, Jailen: checks that energy in equals energy out for every hour, within tolerance
bool EnergyManager::checkBalance(double tolerance) const
{
    for (int h = 0; h < static_cast<int>(results.size()); h++)
    {
        double energyIn;
        double energyOut;

        energyIn = results[h].solarKWh + results[h].batteryToHome + results[h].gridToHome;
        energyOut = results[h].demandKWh + results[h].solarToBattery + results[h].solarToGrid;

        if (energyIn - energyOut > tolerance || energyOut - energyIn > tolerance)
        {
            return false;
        }
    }

    return true;
}

// T1 to T4, Advaith: clears old results when the inputs or settings change
void EnergyManager::clear()
{
    results.clear();
}
