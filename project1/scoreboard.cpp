/*	File:			scoreboard.cpp
	Last Modified:	7-Oct-2024 (To comment out main & printBoard functions not necessary for project)
	Purpose:		Implements the scoreboard for a video game
					The main function is to be written by the students to demonstrate:
						1. addition of random game entries to the scoreboard
						2. removal of game entries from the scoreboard
	Source:			Code Fragments 5.1.1 and 5.1.2 in the zyBook Text
	Simplifications:
		1. Scoreboard is defined as a static array of game entries
		2. Array size is fixed, 10 elements, where each element is a game entry object.
*/
#include <iostream>
using namespace std ;


// Write comments for the following class                                                                     
class GameEntry {
  private:
    string name;        // name of the person earning the score
    int score;          // the person's score value

  public:
    GameEntry(const string& n = "", int s = 0) : name{n}, score{s} {}	// Constructs a game entry with the given arguments
    const string& get_name() const { return name; }						// Returns the user's name
    int get_score() const { return score; }								// Returns the user's score
};	  // end of GameEntry class







// Class for storing high scores ordered within an array
// Write comments for the following class 
class Scoreboard {
  private:
    int capacity;                     // capacity of the array
    int num_entries{0};               // number of actual entries
    GameEntry board[10];              // Array of game entries

  public:
    Scoreboard(int cap = 10) : capacity{cap} {} ;		// Constructs an empty scoreboard with the given capacity for storing entries
    int get_capacity() const { return capacity; }		// Returns the capacity of the scoreboard
    int get_num_entries() const { return num_entries; }	// Returns the number of current entries stored
    const GameEntry& get_entry(int i) const { return board[i]; }	// Returns a reference to the entry at index i





    // Attempts to add a new score to the scoreboard (if it is high enough)
    void add(int score, const string& name) {
        // is the new entry e really a high score?
        if (num_entries < capacity || score > board[num_entries - 1].get_score()) {
            if (num_entries < capacity)            // no score drops from the board
                num_entries++;                     // so overall number increases

            // shift any lower scores rightward to make room for the new entry
            int j = num_entries - 1;               // index where last entry should be
            while (j > 0 && board[j - 1].get_score() < score) {
                board[j] = board[j - 1];           // shift entry from j-1 to j
                j--;                               // and decrement j
            }
            board[j] = GameEntry(name, score);     // when done, add new entry
        }
    }






    // Removes and returns the scoreboard entry at index i
    GameEntry remove(int i) {
        if (i < 0 || i >= num_entries) {
				cout << "Error - Invalid Index: " << i << " (Number of entries = " << num_entries << ")" << endl ;
				exit (1) ;
		}
		else {
        GameEntry temp{board[i]};                  // save the entry to be removed
        // shift entries to the right of the removed one to the left
        for (int j = i; j < num_entries - 1; j++)  // count up from i
            board[j] = board[j + 1];
        num_entries--;
		for(int k = num_entries; k < 10; k++)		//loop added so we can actually remove entries (Sam Selkregg)
			board[k] = GameEntry("",0);
        return temp;
		}
    }
};  // end of Scoreboard class




//function prototype for the printBoard function that prints the entire scoreboard (written by Sam Selkregg)
//void printBoard(Scoreboard s);
/*
// Code for the following function is to be written by the students.
//Main function written by Sam Selkregg, last modified: 9/12/24
int main() {
				// Initialize a scoreboard having capacity of 10 entries
				Scoreboard board(10);
				// Add a few game entries with unsorted scores
				// display the entry and the scoreboard (sorted) after each insertion 
				board.add(10, "Bill Conte");
				cout << endl << board.get_entry(0).get_name() << " " << board.get_entry(0).get_score() << endl;
				printBoard(board);
				
				board.add(24, "Bob Barker");
				cout << endl << board.get_entry(0).get_name() << " " << board.get_entry(0).get_score() << endl;
				printBoard(board);
				
				board.add(3, "Bud Weiser");
				cout << endl << board.get_entry(2).get_name() << " " << board.get_entry(2).get_score() << endl;
				printBoard(board);
				
				board.add(36, "Wise Guy");
				cout << endl << board.get_entry(0).get_name() << " " << board.get_entry(0).get_score() << endl;
				printBoard(board);
				
				board.add(100, "Sam Selkregg");
				cout << endl << board.get_entry(0).get_name() << " " << board.get_entry(0).get_score() << endl;
				printBoard(board);
				
				board.add(95, "Chef Marco Pierre White");
				cout << endl << board.get_entry(1).get_name() << " " << board.get_entry(1).get_score() << endl;
				printBoard(board);
				
				board.add(90, "Stone Cold Steve Austin");
				cout << endl << board.get_entry(2).get_name() << " " << board.get_entry(2).get_score() << endl;
				printBoard(board);
				
				// remove a few game entries from the scoreboard
				// display the entry and the scoreboard (sorted) after each removal
				cout << endl << board.get_entry(3).get_name() << " " << board.remove(3).get_score() << endl;
				printBoard(board);
				
				cout << endl << board.get_entry(5).get_name() << " " << board.remove(5).get_score() << endl;
				printBoard(board);
				
				cout << endl << board.get_entry(1).get_name() << " " << board.remove(1).get_score() << endl;
				printBoard(board);
				
				// test the condition when the scoreboard is full and another entry is to be added
				cout << endl;
				board.add(101, "The Undertaker");
				board.add(102, "Cheesemaster");
				board.add(103, "The Night King");
				board.add(104, "Moose Flannigan");
				board.add(105, "Guy Fieri");
				board.add(106, "Master Chief");
				printBoard(board);
				
				//Board is full & min score is 10
				cout << endl;
				board.add(9, "Diden T. Cutit");
				printBoard(board);
				
				// test the conditions when an entry at invalid index is to be removed 
				cout << endl;
				board.remove(100);
	
    return EXIT_SUCCESS;
}
*/
/*
//function implementation to print the scoreboard (Sam Selkregg)
void printBoard(Scoreboard s){
	cout << endl;
	for(int i = 0; i < s.get_capacity(); i++){
		cout << (i+1) << ". " << s.get_entry(i).get_name() << " " << s.get_entry(i).get_score() << endl;
	}
}*/