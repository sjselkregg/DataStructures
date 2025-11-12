Assignment: Project 1
Course:		CPSC 237-020
Name:		Sam Selkregg

DESCRIPTION: The purpose of this project is to open a file and count the occurance of each distinct token in a file.
This is done using four different data structures; parallel arrays, an array of unsorted objects, an array of objects, 
and a vector of objects. The first three structures mentioned will have a cap of 10 tokens to be tracked. The vector 
will keep track of an unlimited number of tokens. 

When a user starts the program, the user will be prompted to provide the name of a text file. The program will then
check if the file can be opened. If not, the user will be prompted to try again. If so, the user will be presented
with a menu to determine the data structure to be used to read the file & store the data. If a valid choice is given, 
the file will read according to input. If not the user will try again. The user can continue to perform these actions
on the same file until the user enters the choice to exit the program.


HEADER & IMPLEMENTATION FILES USED:
	p1.cpp
	WordData.h
	WordData.cpp
	scoreboard.cpp
	

DATA FILES USED FOR TESTING:
	projectOneData.txt
	p1d2.txt
	
COMMANDS TO RUN IN ACAD SERVER:

	TO COMPILE:
	g++ p1.cpp WordData.cpp scoreboard.cpp -o p1.exe
	
	TO RUN:
	./p1.exe
	
	
FURTHER ANALYSIS: I believe the most efficient implementation within this project is a vector of objects. It provides
the most flexibility as far as how many tokens can be stored & displayed. It can either use conditionals to stop reading
new tokens after a certain amount, or to stop printing after a certain amount. Another positive regarding this method is 
the fact that it uses a standard library that has been extensively tested. This aspect will allow many programmers to 
modify/understand the program with ease. Since, many of the operations are done using a standard library that many 
are experienced with. This library can also handle both user & standard library defined data types allowing for great 
flexibility. 

To make this program more efficient, we can define our own vector class. This way we can write operations that will 
run more efficiently according to what the goals are for this project. The only downside to this is it could minimize 
the universal ease of updates across all programmers. A new programmer modifying this will have to understand how 
we implemented our vector class, rather than using their understanding of the standard vector class. 
