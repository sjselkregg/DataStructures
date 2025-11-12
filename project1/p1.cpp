/*
	Course:			CPSC 237-020
	File Name: 		p1.cpp
	Created By: 	Sam Selkregg
	Last Modified:	7-Oct-2024
	Purpose:		Main cpp file to run our program according to specifications of project1. The program
					will open a file according to user input. It will then read each word of that file, & store each 
					unique word as a token. It will then count up the occurences of each token. Finally the results
					will be output to the user in table format.
	Resource:		(iostream, standard IO library), (fstream, standard library to handle IO with files), (string.h, 
					standard library to handle functionality with strings), (iomanip, standard library to manipulate output in table format), (WordData.h, provided by Dr. Hussain to create WordData objects), ("scoreboard.cpp, provided by Dr. Hussain to store & sort data), (vector, standard library to provide vector functionality)
*/
#include <iostream>
#include <fstream>
#include <string.h>
#include <iomanip>
#include "WordData.h"
#include "scoreboard.cpp"
#include <vector>

using namespace std;

string open_file();
int activate_menu(ifstream &f);

//reading functions
void run_parallel(ifstream &f);
void run_unsorted(ifstream &f);
void run_sorted(ifstream &f);
void run_vector(ifstream &f);

//display functions
void print_parallel(string tkns[], int cnts[]);
void print_objects(WordData tkns[]);
void print_objects(vector <WordData> tkns);
void print_sorted(Scoreboard tkns);


/*
	Function: main
	Purpose: Controls logic of our program. Calls to open_file, then opens a file. While the user does not
			 select a 5, activate_menu will continue to run. When 5 is called, the file will close, and 0 will be returned.
	Parameters: N/A
	Returns: 0: signalling to end the program successfully.
*/
int main(){
	
	ifstream inputFile;
	string inputData = open_file();			//check if file opens & set inputData as the file's name
	inputFile.open(inputData);				//open user specified file
	do{
	}while(activate_menu(inputFile)!=5);	//runs the program until the user selects 5
	inputFile.close();
	
	return 0;
}

/*
	Function:	open_file
	Purpose:	Opens a data file containing words to be read by one of the functions in our program. Will check to 
				see if a file exists by attempting to open it. If it fails, the user will be prompted to 
				try again with another file name. When successful, the file will be closed & the string of the 
				successful file name will return.
	Parameters:	N/A
	Returns:	string inData: the string containing the name of the file successfully opened.
*/
string open_file(){
	ifstream inFile;
	string inData;
	do{
		cout << "Provide a name for a text file to be opened: ";
		getline(cin, inData);		//Store user input
		inFile.open(inData);		//open file to check validity
		if(inFile.fail()){			//Checks to see if the file provided is valid/accessible
			cout << "There has been an error opening your file. The file may not exist or be accessible. Try again." << endl;
		}
	}while(inFile.fail());			//Will run again until the user provides an acceptible file
	inFile.close();					
	return inData;					//returns the name of a file that can be successfully opened
}

/*
	Function: 	activate_menu(ifstream &f)
	Purpose: 	Will first display a menu to the user prompting him/her to make a choice. activate_menu will then
				determine if the choice is valid. The user will have to retry if not. If so, the function corresponding
				to the user's choice will execute.
	Parameters: &f: A reference to the file to be used by the menu functions for reading data.
	Returns: 	The integer value of the choice input by the user.
*/
int activate_menu(ifstream &f){
	int choice;
	do{										//display menu & gather a choice
		cout << "Select one of the following:" << endl;
		cout << "1: PARALLEL ARRAYS" << endl;
		cout << "2: OBJECTS ARRAY (unsorted)" << endl;
		cout << "3: OBJECTS ARRAY (sorted)" << endl;
		cout << "4: STL VECTOR" << endl;
		cout << "5: EXIT" << endl;
		cin >> choice;
		if((choice<1)||(choice>5)){
			cout << "Invalid choice, try again." << endl;
		}
	}while((choice<1)||(choice>5));			//continue to promp the user to enter a choice until it is valid
	
	if(choice==1){							//conditional structure to run options based on a choice
		run_parallel(f);					//run parallel arrays function
		return choice;
	}else if(choice==2){
		run_unsorted(f);					//run unsorted objects of WordData function
		return choice;
	}else if(choice==3){
		run_sorted(f);						//run sorted objects function using scoreboard.cpp
		return choice;
	}else if(choice==4){
		run_vector(f);						//run objects of WordData function using the <vector> library
		return choice;
	}else{
		return choice;						//return choice each time so the main function can terminate or continue
	}
}
		
//READING FUNCTIONS

/*
	Function:	run_parallel(ifstream &f)
	Purpose:	Uses parallel arrays to find occurances of the first 10 words in a file. Then, will call on 
				print_parallel to print the results to the user.
	Parameters:	&f: reference to the file to be used for reading data.
	Returns:	N/A
*/
void run_parallel(ifstream &f){
	string tokens[10] = {};			//array of tokens found
	int counts[10] = {};			//array of the tokens corresponding counrs
	string currToken;				//variable to store the current token read
	f.clear();				//clear any flags associated with our file pointer
	f.seekg(0);				//set our file pointer to point to the beginning of the file
	
	while(f >> currToken){				//While the input stream from the file is reading data
		for(int i = 0; i < 10; i++){
			if(currToken==tokens[i]){		
				counts[i]++;				//increase the count if we found a token
				break;						
			}else if((currToken!=tokens[i])&&(counts[i]==0)){   //if there is a new token, makes sure the count is 0
				tokens[i]=currToken;		//set a new token
				counts[i]++;				
				break;					
			}
		}
	}
	
	print_parallel(tokens, counts);		//print the data to the user
}

/*
	Function:	run_unsorted(ifstream &f)
	Purpose:	Uses WordData objects to find occurances of the first 10 words in a file. Then, will call on 
				print_parallel to print the results to the user. These results will be unsorted.
	Parameters:	&f: reference to the file to be used for reading data.
	Returns:	N/A
*/
void run_unsorted(ifstream &f){
	WordData tokens[10] = {};		//WordData array containing our tokens and their counts
	string currToken;
	
	f.clear();			//clear file pointer flags & set it to beginning of the file
	f.seekg(0);
	
	while(f >> currToken){			//continue reading while the stream returns true
		for(int i = 0; i<10; i++){
			if(currToken==tokens[i].getWord()){
				tokens[i]++;			//increase the count for a found token
				break;
			}else if((currToken!=tokens[i].getWord())&&(tokens[i].getCount()==0)){
				tokens[i].setWord(currToken);		//add new found token to list
				tokens[i]++;
				break;
			}
		}
	}
	print_objects(tokens);		//print data in table format for user
}
	
/*
	Function:	run_sorted(ifstream &f)
	Purpose:	Uses a Scoreboard object imported from scoreboard.cpp to find occurances of the first 10 words in 
				a file. Each token will be treated as a game entry to be added to a Scoreboard. Then, will call on print_parallel to print the results to the user. These results will be sorted.
	Parameters:	&f: reference to the file to be used for reading data.
	Returns:	N/A
*/
void run_sorted(ifstream &f){
	Scoreboard tokens(10);			//create a scoreboard with 10 spaces for entries (tokens)
	string currToken;
	
	f.clear();			//clear flags & set pointer to beginning of file
	f.seekg(0);
	
	while(f >> currToken){		
		for(int i = 0; i<10; i++){
			if(currToken==tokens.get_entry(i).get_name()){	//we found a token already in our scoreboard
				int temp = tokens.get_entry(i).get_score();	//create a temporary object
				temp++;							//increase the score of the temporary object by 1
				tokens.remove(i);				//remove the current object 
				tokens.add(temp, currToken);	//add temporary object with proper score
				break;
			}else if((currToken!=tokens.get_entry(i).get_name())&&(tokens.get_entry(i).get_score()==0)){
				tokens.add(1, currToken);		//add new token to board
				break;
			}
		}
	}
	print_sorted(tokens);	//print data to user
}

/*
	Function:	run_vector(ifstream &f)
	Purpose:	Uses a vector of WordData objects, imported from the <vector> library, to find the number of 
				occurances of words in a file. There is no limit to the amount of words this function will keep track of. Then, will call on print_parallel to print the results to the user. These results will be unsorted.
	Parameters:	&f: reference to the file to be used for reading data.
	Returns:	N/A
*/
void run_vector(ifstream &f){
	vector <WordData> tokens;		//vector of WordData objects
	string currToken;
	
	f.clear();		//clear flags and set pointer
	f.seekg(0);
	
	while(f >> currToken){
		bool found = false;			//conditional to determine if we found a token within scope of conditional
		for(int i = 0; i<tokens.size(); i++){		
			if(currToken==tokens[i].getWord()){
				tokens[i]++;
				found = true;		//we found a token that we have already recorded
				break;
			}
		}
		if(!found){					//if we did not find this token, it must be added to the data
			WordData newToken(currToken, 1);
			tokens.push_back(newToken);
		}
	}
	print_objects(tokens);
}

//DISPLAY FUNCTIONS

/*
	Function: 	print_parallel
	Purpose:	Prints data from run_parallel in table format to the user.
	Parameters:	string tkns[]: the array of tokens found, int cnts[]: the number of occurances of each token
	Returns: N/A
*/
void print_parallel(string tkns[], int cnts[]){
	cout << endl;
	cout << "PARALLEL ARRAYS" << endl;
	cout << "-------------------------" << endl;
	cout << " Word       Frequency" << endl;
	cout << "-------------------------" << endl;
	for(int i = 0; i<10; i++){
		if(cnts[i]>0){
			cout << left << setw(16) << tkns[i] << cnts[i] << endl;		//allign left & use setw for table format
		}
	}
	cout << endl;
}

/*
	Function: 	print_objects
	Purpose:	Prints data from run_unsorted in table format to the user.
	Parameters:	WordData tkns[]: array of WordData objects
	Returns: N/A
*/
void print_objects(WordData tkns[]){
	//PRINT THE DATA:
	cout << endl;
	cout << "UNSORTED OBJECTS" << endl;
	cout << "-------------------------" << endl;
	cout << " Word       Frequency" << endl;
	cout << "-------------------------" << endl;
	for(int i = 0; i<10; i++){
		if(tkns[i].getCount() > 0){
			cout << left << setw(16) << tkns[i].getWord() << tkns[i].getCount() << endl;
		}
	}
	cout << endl;
}

/*
	Function:	print_objects
	Purpose:	Prints data from run_vector in table format to the user.
	Parameters:	vector <WordData> tkns: a vector of WordData objects
	Returns:	N/A
*/
void print_objects(vector <WordData> tkns){
	//PRINT THE DATA:
	cout << endl;
	cout << "STL VECTOR" << endl;
	cout << "-------------------------" << endl;
	cout << " Word       Frequency" << endl;
	cout << "-------------------------" << endl;
	for(int i = 0; i<tkns.size(); i++){
		if(tkns[i].getCount() > 0){
			cout << left << setw(16) << tkns[i].getWord() << tkns[i].getCount() << endl;
		}
	}
	cout << endl;
}

/*
	Function:	print_sorted
	Purpose:	Prints data from run_sorted in table format to the user.
	Parameters:	Scoreboard tkns: a Scoreboard of game_entry(s) representing tokens & their occurances
	Returns:	N/A
*/
void print_sorted(Scoreboard tkns){
	//PRINT THE DATA:
	cout << endl;
	cout << "OBJECTS ARRAY (SORTED)" << endl;
	cout << "-------------------------" << endl;
	cout << " Word       Frequency" << endl;
	cout << "-------------------------" << endl;
	for(int i = 0; i<10; i++){
		if(tkns.get_entry(i).get_score() > 0){
			cout << left << setw(16) << tkns.get_entry(i).get_name() << tkns.get_entry(i).get_score() << endl;
		}
	}
	cout << endl;
}