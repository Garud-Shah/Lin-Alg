# README or whatever

Put these as the first few lines for the corresponding problems!
The output is a sequence of matrices that is valid LaTeX *mathmode* code, and a sequence of row operations which is valid *textmode* code.

The final output is an augmented matrix. This is the RREF-transformed matrix.

This code is for Gaussian Elimination.

# Homework 1
## Section 1.2
The following is the start of the C++ file.
### Problem 1.2.1
#### Problem 1.2.1a
    // ----------------------------------------------
    //             INPUT SECTION BEGINS
    // ----------------------------------------------
        int rws = 3;
        int cls = 2;
        vector<frac> m1 = {
            frac(2) , frac(1),
            frac(1) , frac(2),
            frac(-2), frac(2)
        };
        vector<frac> output = {
            frac(0),
            frac(3),
            frac(6)
        };
    // ----------------------------------------------
    //              INPUT SECTION ENDS
    // ----------------------------------------------
#### Problem 1.2.1b
    // ----------------------------------------------
    //             INPUT SECTION BEGINS
    // ----------------------------------------------
        int rws = 3;
        int cls = 3;
        vector<frac> m1 = {
            frac(-1), frac(2) , frac(1),
            frac(3) , frac(0) , frac(2),
            frac(-1), frac(-1), frac(1)
        };
        vector<frac> output = {
            frac(2) ,
            frac(-1),
            frac(2)
        };
    // ----------------------------------------------
    //              INPUT SECTION ENDS
    // ----------------------------------------------
#### Problem 1.2.1c
    // ----------------------------------------------
    //             INPUT SECTION BEGINS
    // ----------------------------------------------
        int rws = 4;
        int cls = 4;
        vector<frac> m1 = {
            frac(1), frac(2), frac(-5), frac(-1),
            frac(-2), frac(-2), frac(6), frac(-2),
            frac(1), frac(0), frac(-1), frac(9),
            frac(0), frac(-1), frac(2), frac(-1)
        };
        vector<frac> output = {
            frac(-3) ,
            frac(-4),
            frac(-7),
            frac(4)
        };
    // ----------------------------------------------
    //              INPUT SECTION ENDS
    // ----------------------------------------------
### Problem 1.2.2
