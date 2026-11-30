/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: battery.h
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
Battery class: tracks charge within capacity, minimum, and rate limits.
*/

#ifndef BATTERY_H
#define BATTERY_H

class Battery
{
private:
    double capacityKWh;
    double minChargeKWh;
    double maxRateKW;
    double chargeKWh;

public:
    Battery();
    bool setLimits(double capacity, double minPercent, double maxRate);
    double charge(double amountKWh);
    double discharge(double amountKWh);
    double getCharge() const;
    double getCapacity() const;
    double getMinPercent() const;
    double getMaxRate() const;
    void reset();
    void print() const;
};

#endif
