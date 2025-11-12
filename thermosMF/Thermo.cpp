#include <iostream>
#include "Thermo.h"
#include <unistd.h>
using namespace std;

/*
* Thermo.cpp
* Implementation file for Thermo.h created by Sam Selkregg on 9/6/24
* Updated: 9/10/24
*/

//Constructor to call on the constructor of the parent to initialize the counter variable
Thermo::Thermo(int init) : Counter(init){

}

//decrements this object's member variable found in the parent class
void Thermo::decrement(int delta){
    delta = delta * -1; //change delta to negative
    this->increment(delta); //uses the parent increment function with a negative number to decrement
}

//runs the heater, increases the temp by 2 until the desired temp is reached
void Thermo::runHeater(Thermo c, int tempChoice){
	cout << endl << "Heater: ON" << endl;
    cout << endl << "Current Temperature: " << c.get_value() << endl;
    do{
        sleep(2); //increment the time by 2 seconds 
        c.increment(2);
        cout << "Current Temperature: " << c.get_value() << endl;
    }while(c.get_value()<tempChoice); //increases temp while temp is less than desired choice
    cout << "You are as close to your current temperature as this system allows." << endl;
    cout << "Current Temperature: " << c.get_value() << endl;
	cout << "Heater: OFF" << endl;
}

//runs the ac, uses the decrement function to decrease temperature by 2 until desired temp is reached
void Thermo::runAC(Thermo c, int tempChoice){
	cout << endl << "AC: ON" << endl;
    cout << endl << "Current Temperature: " << c.get_value() << endl;
    do{
        sleep(2); //increments the time by 2 seconds
        c.decrement(2);
        cout << "Current Temperature: " << c.get_value() << endl;
    }while(c.get_value()>tempChoice); //decreases temp while temp is greater than desired choice
    cout << "You are as close to your current temperature as this system allows." << endl;
    cout << "Current Temperature: " << c.get_value() << endl;
	cout << "AC: OFF" << endl;
}