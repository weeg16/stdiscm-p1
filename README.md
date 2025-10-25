# **P1 - Threaded Prime Number Search**

**Objective** :  Basic threading

**Task** : Write a program that will create an x number of threads that will search for prime numbers to a given y number.  The values x and y should be configurable in a separate config file.

## **Variant Summary**

* **`A1`** = Print immediately (Thread id and time stamp should be included.)
* **`A2`** = Wait until all threads are done then print everything
* **`B1`** = Straight division of search range. (ie for 1 - 1000 and 4 threads the division will be 1-250, 251-500, and so forth)
* **`B2`** = The search is linear but the threads are for divisibility testing of individual numbers.

## **Configuration**

Each variant's behavior is controlled by the `config.txt` file located in its folder.

* **`x`** = number of threads to use
* **`y`** = the upper limit to search for primes (up to y)

## **How to run!**

### **Method 1**: 

1. Go to the **"Run and Debug"** panel (bug icon).
2. At the top, **select the variant you want to run** from the dropdown menu (`Debug Variant X (aX_bX)`).
3. Press **F5** (to debug) or **Ctrl+F5** (run without debugging).

### **Method 2**:

1.  Open your terminal and navigate into any of the variant folders:
    ```bash
    cd path/to/project/variant-X
    ```
2.  Run the `g++` (or your compiler) command directly:
    ```bash
    g++ a1_b1.cpp -o a1_b1.exe -std=c++17
    ```
3.  Run the executable by typing:
    ```bash
    .\main.exe 
    ```