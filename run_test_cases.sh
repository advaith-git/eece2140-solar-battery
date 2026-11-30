#!/bin/bash
# EECE 2140 Solar Panel and Battery System
# Runs the test cases from the test table (TC1 to TC26) and prints the
# lines to compare against the "Expected result" column.
# Usage: bash run_test_cases.sh   (from the repository root, after building solar_sim)

if [ ! -x ./solar_sim ]; then
    echo "Build first: g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o solar_sim"
    exit 1
fi

# Bad input files used by TC3 and TC5
{ echo "hour,sunlight_wm2"; echo "0,0"; echo "1,12abc"; for h in $(seq 2 23); do echo "$h,0"; done; } > /tmp/bad_text.csv
printf "hour,demand_kwh\n0,1\n1,1\n2,1\n" > /tmp/short.csv

run() {
    echo "===== $1 ====="
    printf "$2" | ./solar_sim | grep -v -E "^ ?[0-9]+\. |=====|^$" | sed 's/Choose an option: //g'
    echo
}

run "TC1  T1 load sunny file" "1\ndata/sunlight_sunny.csv\n0\n"
run "TC2  T1 file does not exist" "1\ndata/nope.csv\n0\n"
run "TC3  T1 number followed by text" "1\n/tmp/bad_text.csv\n0\n"
run "TC4  T2 load demand file" "2\ndata/demand_typical.csv\n0\n"
run "TC5  T2 file under 24 hours" "2\n/tmp/short.csv\n0\n"
run "TC6  T3 panel 20 m^2 at 20%" "1\ndata/sunlight_sunny.csv\n3\n20\n20\n0\n"
run "TC7  T3 negative and text input" "3\n-5\nabc\n20\n20\n0\n"
run "TC8  T4 battery 13.5, 10, 5" "4\n13.5\n10\n5\n0\n"
run "TC9  T4 minimum charge out of range" "4\n13.5\n80\n10\n5\n0\n"
run "TC10 T5 sunny day" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n5\n0\n"
run "TC11 T5 run before loading" "5\n0\n"
run "TC12 T5 cloudy day" "1\ndata/sunlight_cloudy.csv\n2\ndata/demand_typical.csv\n5\n0\n"
run "TC13 T6 7-day run" "1\ndata/sunlight_week.csv\n2\ndata/demand_week.csv\n6\n0\n"
run "TC14 T6 only 24 hours loaded" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n6\n0\n"
run "TC15 T7 summary after sunny run" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n5\n7\n0\n"
run "TC16 T7 summary before any run" "7\n0\n"
run "TC17 T7 summary after loading new data" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n5\n1\ndata/sunlight_cloudy.csv\n7\n0\n"
run "TC18 T8 save results" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n5\n8\n/tmp/tc18_results.csv\n0\n"
echo "TC18 line count of /tmp/tc18_results.csv: $(wc -l < /tmp/tc18_results.csv)"
echo
run "TC19 T8 folder does not exist" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n5\n8\nno_such_folder/out.csv\n0\n"
run "TC20 T9 compare 5 and 20 kWh" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n9\n5\n20\n0\n"
run "TC21 T9 same capacity twice" "1\ndata/sunlight_sunny.csv\n2\ndata/demand_typical.csv\n9\n10\n10\n0\n"
run "TC22 T10 class tests" "10\n0\n"
run "TC23 Menu letters" "abc\n0\n"
run "TC24 Menu number out of range" "12\n0\n"
run "TC25 Input ends at a number prompt" "3\n"
run "TC26 Combined 7-day run, summary, save" "1\ndata/sunlight_week.csv\n2\ndata/demand_week.csv\n4\n10\n10\n5\n6\n7\n8\n/tmp/tc26_week.csv\n0\n"
echo "TC26 line count of /tmp/tc26_week.csv: $(wc -l < /tmp/tc26_week.csv)"

rm -f /tmp/bad_text.csv /tmp/short.csv /tmp/tc18_results.csv /tmp/tc26_week.csv
