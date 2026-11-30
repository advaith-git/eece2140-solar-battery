/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: load_profile.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
LoadProfile class: hourly household demand.
*/

#include "load_profile.h"

using namespace std;

// T2, Advaith: stores the hourly demand values (kWh)
void LoadProfile::setDemand(const vector<double>& values)
{
    demand = values;
}

// T2, Advaith: number of hours of demand loaded
int LoadProfile::getHours() const
{
    return static_cast<int>(demand.size());
}

// T2, Advaith: demand for one hour, or 0 if the hour is out of range
double LoadProfile::demandAt(int hour) const
{
    if (hour < 0 || hour >= getHours())
    {
        return 0.0;
    }

    return demand[hour];
}

// T2, Advaith: total demand for every loaded hour
double LoadProfile::totalDemand() const
{
    double total;

    total = 0.0;

    for (int h = 0; h < getHours(); h++)
    {
        total = total + demand[h];
    }

    return total;
}
