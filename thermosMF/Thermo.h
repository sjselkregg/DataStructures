#ifndef THERMO_H_
#define THERMO_H_
#include <iostream>
#include "counter.h"

/*
* Thermo.h:
* Author: Sam Selkregg   Created: 9/6/24 Updated: 9/10/24
* Thermo (child) class to provide additional functionality to the counter class.
* The counter class was provided by Dr. Hussain on D2L.
*/
using namespace std;

class Thermo : public Counter {
    public:
        Thermo(int init); //constructor for thermo, calls upon parent constructor to initialize
        void decrement(int delta); //additional functionality to decrease temp on our thermostat
        void runHeater(Thermo c, int tempChoice); //heats until the desired temp is reached
        void runAC(Thermo c, int tempChoice); //cools until the desired temp is reached
};



#endif /* THERMO H */