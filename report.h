/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: report.h
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
Report class: summary totals and hourly CSV output.
*/

#ifndef REPORT_H
#define REPORT_H

#include <string>
#include <vector>
#include "energy_manager.h"

// Totals for one run (all values in kWh)
struct EnergyTotals
{
    double solar;
    double demand;
    double solarToHome;
    double solarToBattery;
    double solarToGrid;
    double batteryToHome;
    double gridToHome;
};

class Report
{
public:
    EnergyTotals computeTotals(const std::vector<HourResult>& results) const;
    void printSummary(const std::vector<HourResult>& results) const;
    bool writeHourlyCsv(const std::vector<HourResult>& results, const std::string& filename) const;
};

#endif
