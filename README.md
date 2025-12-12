\# Sensor Data Analyzer (C Project)

=========================================

This project implements a 2D sensor-data analysis tool in C using dynamic memory, matrix processing, algorithms, and file handling.  



\## Features

\- Dynamic allocation of a sensor matrix  

\- Maximum-sum submatrix detection (2D Kadane algorithm variant)  

\- Column-wise sums and averages  

\- Threshold-based filtering for abnormal values  

\- File output (`analysis\_output.txt`)  

\- Modular C code with functions and error handling  



\## How to Build \& Run (MSYS2 + GCC)

=========================

Compile:

```bash

gcc main.c -o program



Run:

./program



Example Output

====================

=== Sensor Data Analyzer ===

Enter number of rows: 3

Enter number of columns: 3



Matrix (3x3):

3  5  3

6  1  9

4  4  2



Maximum Sum Submatrix = 40



Column-wise sums and averages:

Column 0: sum = 13, avg = 4.33

Column 1: sum = 10, avg = 3.33

Column 2: sum = 14, avg = 4.67



Enter threshold value: 5

Cells above threshold 5:

(1,0) = 6

(1,2) = 9

(2,0) = 6



Results written to analysis\_output.txt



Folder structure

================

sensor-analyzer/

│-- main.c

│-- README.md

│-- analysis\_output.txt  (generated after running program)

└-- .gitignore



Skills Demonstrated

====================

* Dynamic memory (malloc/free)
* Pointers \& 2D arrays
* Algorithm implementation
* File handling
* Modular programming
* CLI input \& error checks



License

==========

MIT License





