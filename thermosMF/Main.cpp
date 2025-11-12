
/*	
*	Main.cpp obtained from Dr. Hussain's lecture slides. Modified by Sam Selkregg 9/10/24
	Main function to test functionality of our Thermometer.
	Thermometer uses counter.h (which was provided on D2L by Dr. Hussain) as a parent class
	but adds functionality to act as our Thermostat. Here a user can run the program, enter in a desired
	temperature, and watch our device in action!
*/
#include <iostream>
#include "counter.h"
#include "Thermo.h"

using namespace std;

int getTemp(); //Function Prototype to get the current temperature from the user.

int main() {
	int setPoint (70), roomTemp;  
	roomTemp = getTemp();
	Thermo c(roomTemp);    
	if (roomTemp > setPoint)  c.runAC(c, setPoint); //Must call the object to run the AC or there will be scope issues.
	else if (roomTemp<setPoint) c.runHeater(c, setPoint); //object must be called again to avoid scope errors.
	else cout << "The temperature is already at your desired temperature!" << endl; 


	return EXIT_SUCCESS;
}

/**
*Gets the current temperature from the user. Rejects outstanding input.
*Function must be in main.cpp to allow for a getTemp call prior to a thermo device 
*being created.
*/
int getTemp(){
	cout << endl << "Input current temperature: ";
	int temp;
	cin >> temp;
	if(temp>120){
		cout << "Temp set to max: 120" << endl;
		return 120;
	}else if(temp<0){
		cout << "Temp set to min: 0" << endl;
		return 0;
	}
	
	return temp;
	
}