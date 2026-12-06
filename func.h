#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define DEPTH 5
typedef struct{ 
    int Ra;
    int Rb;
}resistor;
typedef struct{
    float ratio;
    resistor r;
    float error;
}result;
//returns a pointer to the array of correct resistor series
int* resistor_Series(const int series);

//Computes the voltage division ratio
float compute_ratio(resistor r);    

int compare_ratio(float ratio, float new_ratio,int depth,resistor r,result* result_list);

//creates a new tab with the resistor values multuplied
int* multiply_resistor_series(int* resistor_series,int series,int multiplier);
