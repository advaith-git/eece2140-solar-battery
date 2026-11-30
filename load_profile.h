/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: load_profile.h
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
LoadProfile class: hourly household demand.
*/

#ifndef LOAD_PROFILE_H
#define LOAD_PROFILE_H

#include <vector>

class LoadProfile
{
private:
    std::vector<double> demand;

public:
    void setDemand(const std::vector<double>& values);
    int getHours() const;
    double demandAt(int hour) const;
    double totalDemand() const;
};

#endif
