/*
EECE 2140 Computing Fundamentals for Engineers
Project: Solar Panel and Battery System
File: input_reader.h
Names: Advaith Nair, Jailen Patel
Date: November 29, 2026
CSV reading and input prompts.
*/

#ifndef INPUT_READER_H
#define INPUT_READER_H

#include <string>
#include <vector>

const int HOURS_PER_DAY = 24;
const int HOURS_PER_WEEK = 168;

bool readHourlyCsv(const std::string& filename, std::vector<double>& values, std::string& errorMessage);
double promptDouble(const std::string& prompt, double minValue, double maxValue);
std::string promptLine(const std::string& prompt);

#endif
