/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: battery.cpp
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
Battery class: tracks charge within capacity, minimum, and rate limits.
*/

#include <iostream>
#include <algorithm>
#include "battery.h"

using namespace std;

// T4, Jailen: default battery is 13.5 kWh, 10% minimum, 5 kW rate
Battery::Battery()
{
    capacityKWh = 13.5;
    minChargeKWh = 1.35;
    maxRateKW = 5.0;
    chargeKWh = minChargeKWh;
}

// T4, Jailen: sets the limits and starts the battery at its minimum charge
bool Battery::setLimits(double capacity, double minPercent, double maxRate)
{
    if (capacity <= 0.0 || minPercent < 0.0 || minPercent >= 100.0 || maxRate <= 0.0)
    {
        return false;
    }

    capacityKWh = capacity;
    minChargeKWh = capacity * minPercent / 100.0;
    maxRateKW = maxRate;
    reset();
    return true;
}

// T4, Jailen: stores up to amountKWh within the rate limit and capacity, returns amount stored
double Battery::charge(double amountKWh)
{
    double accepted;
    double room;

    if (amountKWh <= 0.0)
    {
        return 0.0;
    }

    room = capacityKWh - chargeKWh;
    accepted = min(amountKWh, maxRateKW);
    accepted = min(accepted, room);

    chargeKWh = chargeKWh + accepted;
    return accepted;
}

// T4, Jailen: gives out up to amountKWh within the rate limit and minimum, returns amount given
double Battery::discharge(double amountKWh)
{
    double delivered;
    double available;

    if (amountKWh <= 0.0)
    {
        return 0.0;
    }

    available = chargeKWh - minChargeKWh;
    delivered = min(amountKWh, maxRateKW);
    delivered = min(delivered, available);

    chargeKWh = chargeKWh - delivered;
    return delivered;
}

// T4, Jailen: current charge in kWh
double Battery::getCharge() const
{
    return chargeKWh;
}

// T9, Jailen: capacity in kWh
double Battery::getCapacity() const
{
    return capacityKWh;
}

// T9, Jailen: minimum charge as a percent of capacity
double Battery::getMinPercent() const
{
    return minChargeKWh / capacityKWh * 100.0;
}

// T9, Jailen: maximum charge and discharge rate in kW
double Battery::getMaxRate() const
{
    return maxRateKW;
}

// T4, Jailen: puts the battery back at its minimum charge before a run
void Battery::reset()
{
    chargeKWh = minChargeKWh;
}

// T4, Jailen: prints the battery settings
void Battery::print() const
{
    cout << "Battery: " << capacityKWh << " kWh capacity, "
         << minChargeKWh << " kWh minimum, "
         << maxRateKW << " kW max rate" << endl;
}
