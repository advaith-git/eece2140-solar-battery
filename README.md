# Solar Panel and Battery System Simulator

EECE 2140 Computing Fundamentals for Engineers, Fall 2026, Team 3

## Team Members

| Name | Main responsibilities |
|---|---|
| Advaith Nair | Input file reading and checks, SolarPanel, LoadProfile, 7-day simulation, splitting the code into class files, bug fixes, sample data. Project Leader for Iteration 3. |
| Jailen Patel | Battery, energy balance check, Report (summary and CSV output), class tests, README and documentation. Project Leader for Iterations 2 and 4. |
| Both | Hourly energy routing in EnergyManager, battery size comparison, testing each other's tasks, reviewing each other's pull requests. |

## Project Description

This is a C++ console program that simulates a home with rooftop solar panels, a battery, and a connection to the power grid. It answers one question: hour by hour, where should the home's solar energy go, and how much of the home's daily electricity can solar and a battery cover?

Solar panels make the most energy around noon, but homes use the most energy in the morning and evening. The program shows how a battery shifts solar energy from midday to the evening, how much the home still needs from the grid, and how the answer changes with the weather and the battery size.

## How the System Works

The program steps through the day one hour at a time. For each hour it does the following:

1. It works out how much energy the panels made: `sunlight (W/m^2) / 1000 x panel area (m^2) x efficiency`. With the default 20 m^2 panel at 20% efficiency, 899 W/m^2 of sunlight makes 3.596 kWh in that hour.
2. If the panels made enough for the home, the home takes what it needs, the extra charges the battery, and anything the battery cannot hold goes to the grid.
3. If the panels did not make enough, the home uses all of the solar, the battery covers as much of the gap as it can, and the grid covers the rest.
4. The battery has three limits. It cannot go above its capacity (13.5 kWh by default), cannot drop below its 10% reserve (1.35 kWh), and cannot charge or discharge more than 5 kWh in one hour. These defaults match a Tesla Powerwall 2.
5. The program saves that hour's results and moves to the next hour.

After the last hour, the program checks that energy in equals energy out in every hour (within 0.001 kWh), then prints the results.

The code is split into one class per part of the system:

| Class | What it does |
|---|---|
| `SolarPanel` | Stores panel size, efficiency, and hourly sunlight; calculates energy made each hour |
| `Battery` | Stores the charge and limits; `charge()` and `discharge()` only move what the limits allow |
| `LoadProfile` | Stores the home's hourly demand |
| `EnergyManager` | Runs the hour-by-hour loop, stores the results, and runs the energy balance check |
| `Report` | Adds up the results, prints the summary, and writes the CSV file |

## Setup and Run Instructions

You need a C++17 compiler such as `g++`.

1. Clone the repository and move into it:

   ```
   git clone https://github.com/advaith-git/eece2140-solar-battery.git
   cd eece2140-solar-battery
   ```

2. Build the program:

   ```
   g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o solar_sim
   ```

3. Run it from the repository root, so the `data/` file paths work:

   ```
   ./solar_sim
   ```

4. Pick options from the menu. A typical run loads sunlight (option 1), loads demand (option 2), runs a simulation (option 5 or 6), and prints the summary (option 7).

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

## Example Input and Output

**Input files.** Each input file has a header line, then one `hour,value` row for each hour, starting at hour 0. For example, the start of `data/sunlight_sunny.csv`:

```
hour,sunlight_wm2
0,0
1,0
2,0
```

| File | Values | Hours |
|---|---|---|
| `data/sunlight_sunny.csv` | Sunlight on a clear day (W/m^2) | 24 |
| `data/sunlight_cloudy.csv` | Sunlight on a cloudy day (W/m^2) | 24 |
| `data/demand_typical.csv` | Home energy use (kWh per hour), 29.2 kWh total | 24 |
| `data/sunlight_week.csv` | Sunlight for 4 sunny and 3 cloudy days (W/m^2) | 168 |
| `data/demand_week.csv` | Home energy use for 7 days (kWh per hour) | 168 |
| `data/sunlight_bad_missing.csv` | Fault test: blank reading at hour 9 | 24 |
| `data/sunlight_bad_spike.csv` | Fault test: impossible 5000 W/m^2 reading at hour 12 | 24 |

The sample data is generated, not measured. It was shaped to match published averages: about 28 kWh per day for a U.S. home (EIA) and about 1,000 W/m^2 peak sunlight on a clear day (NREL).

**Example run.** Load the sunny day and typical demand, run 24 hours, and print the summary:

```
Choose an option: 1
Enter sunlight CSV file (example: data/sunlight_sunny.csv): data/sunlight_sunny.csv
Loaded 24 hours of sunlight data.

Choose an option: 2
Enter demand CSV file (example: data/demand_typical.csv): data/demand_typical.csv
Loaded 24 hours of demand data, 29.2 kWh total.

Choose an option: 5
 Hour   Solar  Demand Sol>Home  Sol>Bat Sol>Grid Bat>Home Grid>Home  Battery
    0   0.000   0.600    0.000    0.000    0.000    0.000     0.600    1.350
  ...
   13   3.596   1.000    1.000    2.596    0.000    0.000     0.000   12.354
   14   3.468   0.900    0.900    1.146    1.422    0.000     0.000   13.500
  ...
   19   0.772   2.800    0.772    0.000    0.000    2.028     0.000   10.384
  ...
   23   0.000   0.800    0.000    0.000    0.000    0.800     0.000    4.184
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

All values in the table are kWh for that hour. At hour 14 the battery fills up, so the extra solar starts going to the grid. At hour 19 the panels make little, so the battery powers most of the home.

**Example of bad input.** Loading a file with a missing reading gives a clear error, and the program keeps running:

```
Choose an option: 1
Enter sunlight CSV file (example: data/sunlight_sunny.csv): data/sunlight_bad_missing.csv
Error: Line 11: expected hour,value.
```

For a 7-day run, load `data/sunlight_week.csv` and `data/demand_week.csv`, then choose option 6.

## How to Run the Tests

**Class tests.** Choose option 10 from the menu. It runs 19 tests on the SolarPanel, Battery, LoadProfile, EnergyManager, and Report classes and the input reader, and prints PASS or FAIL for each:

```
Choose an option: 10
  PASS  zero sunlight gives zero energy
  PASS  1000 W/m^2 on 10 m^2 at 20% gives 2 kWh
  ...
19 of 19 tests passed.
```

**Test cases.** `run_test_cases.sh` runs the 26 test cases from our test table through the menu, including normal inputs, bad inputs, and edge cases. Build the program first, then run:

```
bash run_test_cases.sh
```

## Repository Layout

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
data/                         sample and faulty input files
docs/                         final technical report, iteration reports,
                              presentation, Excel project plan, meeting notes
```

The final technical report is `docs/Team3_Technical_Report.pdf`. It covers the model, class design, test results, the comparison with real devices, and each member's contributions.

## AI Disclosure

We used Claude, an AI assistant made by Anthropic, throughout this project.

**What Claude helped with**
- **Code:** Advised the process of building the skeleton of the C++ source code for the classes, menu tasks, input checks, class tests, and bug fixes.
- **Data:** generated the sample sunlight and demand files and the faulty test files with a short script.
- **Design and planning:** suggested the file structure, class design, and task breakdown, and explained how each part works.
- **Documents:** drafted the Excel project plan, the presentation slides, and this README.
- **Process:** walked us through setting up Git and GitHub, using branches, opening pull requests, and reviewing each other's work.

**What we did**
- Decided on the project, its scope, and the features to include.
- Added the code to our own files, built it, and ran it.
- Ran every test case and confirmed that the results matched what we expected.
- Reviewed and merged each other's pull requests.
- Checked the reports and slides for accuracy and edited them to reflect our own work.

All code was built and tested by us before being merged, and we are responsible for its correctness.
