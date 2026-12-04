# Solar Panel and Battery System Simulator

EECE 2140 Computing Fundamentals for Engineers
Team: Advaith Nair, Jailen Patel

A C++ console program that simulates a home solar panel and battery system hour by hour. Solar powers the home first, extra solar charges the battery, and anything left goes to the grid. When solar is not enough, the battery covers the gap first and the grid covers the rest. The program reports where the energy went, checks that energy in equals energy out every hour, and can save the hourly results to a CSV file.

## Build

```
g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o solar_sim
```

## Run

```
./solar_sim
```

Run the program from the repository root so the `data/` paths work.

## Example

Load a sunny day, run it, and print the summary:

```
Choose an option: 1
Enter sunlight CSV file (example: data/sunlight_sunny.csv): data/sunlight_sunny.csv
Loaded 24 hours of sunlight data.

Choose an option: 2
Enter demand CSV file (example: data/demand_typical.csv): data/demand_typical.csv
Loaded 24 hours of demand data, 29.2 kWh total.

Choose an option: 5
(hourly table, then)
Energy balance check: passed for every hour.

Choose an option: 7
Summary for 24 hours
  Solar produced:     33.20 kWh
  Home demand:        29.20 kWh
  Solar to battery:   12.15 kWh
  Solar sent to grid: 5.33 kWh
  Taken from grid:    4.16 kWh
Share of home demand met by:
  Solar:   53.84%
  Battery: 31.90%
  Grid:    14.26%
```

For the 7-day run (option 6), load `data/sunlight_week.csv` and `data/demand_week.csv`.

## Menu

| Option | Task |
|---|---|
| 1 | Load sunlight data from CSV |
| 2 | Load household demand from CSV |
| 3 | Set up solar panel and show hourly output |
| 4 | Set up battery |
| 5 | Run 24-hour simulation |
| 6 | Run 7-day simulation |
| 7 | Print summary of last run |
| 8 | Save hourly results to CSV |
| 9 | Compare two battery sizes |
| 10 | Run class tests |
| 0 | Exit |

## Input files

Each input file has one header line, then one `hour,value` row per hour starting at hour 0. Files need at least 24 hours.

| File | Column | Units |
|---|---|---|
| `data/sunlight_sunny.csv` | sunlight_wm2 | W/m^2 averaged over the hour, 24 hours |
| `data/sunlight_cloudy.csv` | sunlight_wm2 | W/m^2 averaged over the hour, 24 hours |
| `data/demand_typical.csv` | demand_kwh | kWh used in the hour, 24 hours |
| `data/sunlight_week.csv` | sunlight_wm2 | W/m^2, 168 hours (7 days) |
| `data/demand_week.csv` | demand_kwh | kWh, 168 hours (7 days) |

## Testing

Option 10 runs 19 class tests. `run_test_cases.sh` runs the test cases from the test table in the report:

```
bash run_test_cases.sh
```

## Repository layout

```
main.cpp                      menu and switch statement
solar_panel.h / .cpp          SolarPanel class
battery.h / .cpp              Battery class
load_profile.h / .cpp         LoadProfile class
energy_manager.h / .cpp       HourResult struct and EnergyManager class
report.h / .cpp               EnergyTotals struct and Report class
input_reader.h / .cpp         CSV reading and input prompts
tasks.h / .cpp                one function per menu option (T1 to T9)
tests.h / .cpp                class tests (T10)
run_test_cases.sh             runs the test table cases
data/                         sample input files
docs/                         iteration reports (PDF), Excel project plan, meeting notes
```

## AI Disclosure

We used Claude, an AI assistant made by Anthropic, throughout this project.

**What Claude helped with**
- **Data:** generated the sample sunlight and demand files and the faulty test files with a short script. The data is synthetic, not measured, and was checked against published averages (U.S. EIA household use and NREL solar irradiance).
- **Design and planning:** suggested the file structure, class design, and task breakdown, and explained how each part works.
- **Documents:** drafted the iteration reports, the test table, the Excel project plan, the presentation slides, and this README.
- **Process:** walked us through setting up Git and GitHub, using branches, opening pull requests, and reviewing each other's work.

**What we did**
- Decided on the project, its scope, and the features to include.
- Wrote the code for our own files, built it, and ran it.
- Ran every test case and confirmed that the results matched what we expected.
- Reviewed and merged each other's pull requests.
- Checked the reports and slides for accuracy and edited them to reflect our own work.

All code was built and tested by us before being merged, and we are responsible for its correctness.