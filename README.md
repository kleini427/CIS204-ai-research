#CIS204-ai-research

1. Program Purpose
   * Identify a problem that will be solved by your program?
        - My program will allow for runners who log their workout data to see long-term trends in their progress and help them find areas to optimize their runs. Without computer analysis, it is hard to tell whether their overall pace is improving, or how external factors like pre-run meals affect their performance. My program solves this by identifying their best and worst performances, locating the overall trend of their fitness, and highlighting aspects where they can improve their running experience (such as pre-workout nutrition).
   * What will someone use your program to do?
        - People will use my program to generate an instant performance report from an input file. This report will help them track their fitness progress, find trends in their workout history, and view other interesting statistics about their performance. The user will be able to view their fastest and slowest run times, see what they ate before their top three best runs, and check whether their overall progress is speeding up or slowing down.
   * How does your program solve this problem?
        - My program will read the user's running data from a tsv file, split the data into different variables, and then use a series of functions to find different statistics and patterns in the data.

2. Input, Output, and Memory Management
   * What input(s) will a user need to provide?
        - The only information the user will have to input is the name of the file to read from and the data entries of any new record they would like to add. Otherwise, the rest of the data is simply read form the given file.
   * What output is the program expected to generate?
        - The program will display the user's fastest and slowest run times along with their corresonding dates. The program will also list the 3 foods the user ate before their best 3 runs and highlight which foods are the best for performance. The program will output their overall fitness trend that shows whether their progress is speeding up or slowing down. Lastly, the program will output the user's average run time, pace, and distance.
   * What variables will your program need to define?
        - a. my program will need a variable for the number or runs the user did.
          b. my program will need a file pointer variable used to read from the user's given tsv file.
          c. my program will need a variable for the file name the user inputs.
          d. my program will need a index variable to point to the user's best run time and the corresponding date.
          e. my program will need a index variable to point to the user's worst run time and the corresponding date.
          f. my program will need variables for the average time, distance, and pace.
          g. my program will need a "slope" variable to calculate the progress over time.
          h. my program will need a dynamic array to hold all the user's run data.
          i. my program will need another temporary array to hold the sorted elements from the original run data array.
   * Identify which of your program's data will live on the stack and which data will live on the heap? Explain why.
        - every variable listed above will go remain in the stack except for the dynamic array to hold all the run data which will go on the heap.
   * Estimate how many bytes your program will need to hold 10 records and 1,000 records. Show the arithmetic you used. You will check this estimate against the real numbers in Part 2.
        - one record will consist of two numerical varaibles for the run time (int) and distance (double) (4 + 8 bytes), it will also house a string variable for the meal the runner ate before hand (+64 bytes), and the record will also contain a string variable for the date of the run (+ 12 bytes). So, 12 + 64 + 12 = 88 bytes per record. Thus, my program will need 880 bytes to hold 10 records and 88,000 bytes to hold 1000 records.

3. Functions Needed
   * Example: `int addNumbers(int a, int b);`
   * List 5–8 functions your program will require.
     - a. the program will need a function that loads existing runs from the .tsv file into the dynamic array. int loadRuns()
       b. the program will need a funtction to add records to the run data. void addRun()
       c. the program needs a function to load all the runs from the dynamic array back into the .tsv file. int saveRuns()
       d. the program will need a function to sort the runs by their time. void sortByTime()
       e. the program will need a function that calculates average time, distance, pace, and overall progress slope. void calculteStats()
       f. the program will need a function to print the final report. void displayReport()
   * Mark which function changes a value through a pointer, which function searches or sorts your records and which function you will write yourself without AI.
        - loadRuns(), addRun(), sortByTime(), and calculateStats() will all change values through pointers.
        - sortByTime() will sort my records by the total run time.
        - I plan on writing calculteStats() and displayReport() by myself without any assistance from AI.

4. Data Structures
   * Define a simple struct to use in your program.
        - One struct I will use in my program is a Run struct that will contain all the data for a given run such as run time (int), distance (double), the date the run took place (string), and the meal eaten before the run (string):
            typedef struct {
                int time;
                double distance;
                char meal[64];
                char date[12];
            } Run;
   * Your records will be stored in an array that grows as the user adds records. Explain why a growing array fits your program better than a fixed-size array. Then name one situation where a linked list would be the better choice.
        - Different users will have anywhere from a few runs to thousands of runs, and they will continue adding new ones over time. A fixed-size array either runs out of space if set too small or wastes memory if set too large, whereas a growing array allocates only the memory needed

        - A linked list would be better if the program frequently inserted or deleted runs in the middle of the history.

5. File Responsibilities - The following files are required in your project submission. Describe the purpose and contents of each file.
   * main.c - Runs the main program flow and user menu. It allocates the dynamic array, prompts for the tsv file name, and calls helper functions to load, add, analyze, and save runs, and frees heap memory before exiting.
   * helpers.h - Acts as the shared header file containing include guards, the Run struct definition, and function prototypes so main.c can call functions defined in helpers.c.
   * helpers.c - Contains the full code implementations for all functions declared in helpers.h including tsv file parsing and saving, sorting, and statistical calculations.

   * The data file that your program saves records to and loads records from. Describe the format of one line in this file.
        - each line will be formatted in the order of date, run time (in seconds), distance, meal. For example:
            "12-6-2026"   1165    2.6     "cliff bar"

        - NOTE: All values in the input and output .tsv files will be delimited by tabs.
        - NOTE: String elements will not have quotes around them in the .tsv input or output files

6. Test Plan - Write a table with at least 6 test cases that you will run in Part 2. Each row needs the input you will type, the output you expect and one sentence on why the case matters. Your table must include:
   * intput: Load `runs.tsv`, add `12-06-2026`, `1165`, `2.6`, `clif bar`           | output: Confirms run was added and prints accurate best/worst times, top 3 meals, averages, and trend. | This matters because it verifies that the file loading, adding, sorting, and stat calculations work under normal use.
   * intput: Add run with `12-07-2026`, `0`, `0.0`, `water`                         | output: Rejects entry that requires a non-zero input with an error requiring values greater than zero. | This matters because it prevents zero values from causing division-by-zero crashes when calculating a run's pace.
   * intput: Type "abc" in the distance run time prompt                             | output: Prints an invalid input error, clears variable, and re-prompts cleanly.                        | This matters becasue it ensures that entering non-numeric input where numeric values are expected does not crash the program.
   * intput: Load an empty tsv file (0 runs) and select View Report                 | output: Prints "No runs recorded yet" instead of running the rest of the program.                      | This matters because it prevents buffer overflow or division by zero when the list is empty.
   * intput: Start with capacity 4, load 3 runs, and add 3 more runs (6 total)      | output: Stores and displays all 6 runs without losing data.                                            | Proves that the program properly expands the heap array when full.
   * intput: Add a run, select Save & Exit, restart program, and reload `runs.tsv`  | output: Newly added run appears in the reloaded list and updated report.                               | Confirms saveRuns() writes data in the exact format loadRuns() reads back.

7. Research Plan - Write a 250 words describing your strategy for using AI to help you to write the code for this project.
   - AI strategy: In part 2, I plan to use AI mainly to help troubleshoot errors and bugs in my code. This ensures that I understand the code and still primarily developeped the program by myself. I plan on splitting my work up by function. Only working on one function at a time and use artificial intelligence primarily to find bugs and syntax errors. This means using function-by function prompts instead of asking AI to generate the whole thing. In addition to trouble shooting, finding bugs, and locating syntax errors, I plan on using generative AI to help structure the more tedious functionalities of the program such as the dynamic array and to keep track of pointers. This is so that I do not accidentally create any major memory issues while developing the program. Likewise, I plan on writing the calculteStats() and displayReport() functions without the assistance of artificial intelligance. This is because I feel very comfortable in my ability to develope these functions error-free on the first try. However, whenever I encounter compiler warnings, segmentation faults, or infinite scanf loops during testing, I will share the specific function and error output with AI to diagnose the bug and capture clear screenshots of both my prompts and my debugging fixes for submission. Ultimately, this balanced approach will let me use AI to debug efficiently while proving I understand my own C code.

## Test Results
   * intput: Load `runs.tsv`, add `12-06-2026`, `1165`, `2.6`, `clif bar`           | output: Confirms run was added and prints accurate best/worst times, top 3 meals, averages, and trend. | This matters because it verifies that the file loading, adding, sorting, and stat calculations work under normal use.  | PASS
   * intput: Add run with `12-07-2026`, `0`, `0.0`, `water`                         | output: Rejects entry that requires a non-zero input with an error requiring values greater than zero. | This matters because it prevents zero values from causing division-by-zero crashes when calculating a run's pace. | PASS
   * intput: Type "abc" in the distance run time prompt                             | output: Prints an invalid input error, clears variable, and re-prompts cleanly.                        | This matters becasue it ensures that entering non-numeric input where numeric values are expected does not crash the program.    | PASS
   * intput: Load an empty tsv file (0 runs) and select View Report                 | output: Prints "No runs recorded yet" instead of running the rest of the program.                      | This matters because it prevents buffer overflow or division by zero when the list is empty.  | PASS
   * intput: Start with capacity 4, load 3 runs, and add 3 more runs (6 total)      | output: Stores and displays all 6 runs without losing data.                                            | Proves that the program properly expands the heap array when full.   | PASS
   * intput: Add a run, select Save & Exit, restart program, and reload `runs.tsv`  | output: Newly added run appears in the reloaded list and updated report.                               | Confirms saveRuns() writes data in the exact format loadRuns() reads back.     | PASS

## Technical Decisions
     I added concise error messages to my helpers.c file to indicate when memory failures happen. Before, the AI didn't have any error messages to inform the user if there was an issue allocating memory for the run data array. This helps to make memory errors visible if any ever occur.