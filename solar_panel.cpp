/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: solar_panel.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
SolarPanel class: turns hourly sunlight into energy output.
*/

#include <iostream>
#include "solar_panel.h"

using namespace std;

// T3, Advaith: default panel is 20 m^2 at 20% efficiency
SolarPanel::SolarPanel()
{
    areaM2 = 20.0;
    efficiency = 0.20;
}

// T3, Advaith: sets panel size and efficiency, rejects values out of range
bool SolarPanel::setSize(double area, double eff)
{
    if (area <= 0.0 || eff <= 0.0 || eff > 1.0)
    {
        return false;
    }

    areaM2 = area;
    efficiency = eff;
    return true;
}

// T1, Advaith: stores the hourly sunlight values (W/m^2)
void SolarPanel::setSunlight(const vector<double>& values)
{
    sunlight = values;
}

// T1, Advaith: number of hours of sunlight loaded
int SolarPanel::getHours() const
{
    return static_cast<int>(sunlight.size());
}

// T3, Advaith: energy in kWh for one hour = (W/m^2 / 1000) * area * efficiency
double SolarPanel::energyAt(int hour) const
{
    if (hour < 0 || hour >= getHours())
    {
        return 0.0;
    }

    return sunlight[hour] / 1000.0 * areaM2 * efficiency;
}

// T3, Advaith: total energy for every loaded hour
double SolarPanel::totalEnergy() const
{
    double total;

    total = 0.0;

    for (int h = 0; h < getHours(); h++)
    {
        total = total + energyAt(h);
    }

    return total;
}

// T3, Advaith: prints the panel settings
void SolarPanel::print() const
{
    cout << "Solar panel: " << areaM2 << " m^2 at "
         << efficiency * 100.0 << "% efficiency, "
         << getHours() << " hours of sunlight loaded" << endl;
}
