/*	File:			scoreboard-solution.cpp
	By:				Dr. Hussain
	Last Modified:	1-Oct-24
	Purpose:		Assignment 3 - Implements the scoreboard for a video game
					The main function is to be written by the students to demonstrate:
						1. addition of random game entries to the scoreboard
						2. removal of game entries from the scoreboard
	Source:			Code Fragments 5.1.1 and 5.1.2 in the zyBook Text
	Simplifications:
		1. Scoreboard is defined as a static array of game entries
		2. Array size is fixed, 10 elements, where each element is a game entry object.
		3. Instead of exceptions, error messages are displayed.
*/
#include <iostream>
using namespace std;

// A representation of an entry on a scoreboard                                                                     
class GameEntry {
  private:
    string name;        // name of the person earning the score
    int score;          // the person's score value

  public:
    // Constructs a game entry with the given arguments
    GameEntry(const string& n = "", int s = 0) : name{n}, score{s} {}

    // Returns the user's name
    const string& get_name() const { return name; }

    // Returns the user's score
    int get_score() const { return score; }
};

// Class for storing high scores ordered within in an array
class Scoreboard {
  private:
    int capacity;                     // capacity of the array
    int num_entries{0};               // number of actual entries
    GameEntry* board;                 // pointer to array of game entries

  public:
    // Constructs an empty scoreboard with the given capacity for storing entries
    Scoreboard(int cap = 10) : capacity{cap}, board{new GameEntry[cap]} {}
        
    // Returns the capacity of the scoreboard
    int get_capacity() const { return capacity; }

    // Returns the number of current entries stored
    int get_num_entries() const { return num_entries; }

    // Returns a reference to the entry at index i
    const GameEntry& get_entry(int i) const { return board[i]; }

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
        if (i < 0 || i >= num_entries) throw out_of_range("Invalid index");
        GameEntry temp{board[i]};                  // save the entry to be removed

        // shift entries to the right of the removed one to the left
        for (int j = i; j < num_entries - 1; j++)  // count up from i
            board[j] = board[j + 1];
        num_entries--;
        return temp;
    }
	
};  // end of Scoreboard class

// New functions added by Dr. Hussain on 10-01-2024 to display an action, an entry/index, and SB
/*	Function:	disp_entry
	Purpose:	To display the entry passed as two paramteres for adding to the SB
	Parameters:	1. score
				2. name
	Returns:	Nothing
*/
void disp_entry (int score, string name) {
	cout <<  "\nAdding " << name << ", " << score << " ... Scoreboard: "  ;
}

/*	Function:	disp_entry
	Purpose:	Overloaded function to display the index of the entry for removing it from the SB
	Parameter:	1. index
	Returns:	Nothing
*/
void disp_entry (int index) {
	cout <<  "\nRemoving entry at index: " << index << " ... Scoreboard: "  ;
}

/*	Function:	disp_SB
	Purpose:	To display all the entries of the SB
	Parameters:	1. Scoreboard object reference 
	Returns:	Nothing
*/
void disp_SB (Scoreboard& s) {
	for (int i=0 ; i < s.get_num_entries() ; i++)
		cout << "[" << i << "] " << s.get_entry(i).get_name() << " " << s.get_entry(i).get_score() << ", " ;
	cout << endl ;
}	

/*	Function:	main
	Purpose:	To demonstrate placing game entries on the SB 
				as well as removing entries at specific indices from the SB.
				Before performing any action, the action is displayed first.
				After performing any action, the scoreboard is displayed.
	Parameters:	None
	Functions Called:	disp_entry (int, string), disp_entry (int), disp_SB (Scoreboard&)
	Classes Used:		Scoreboard, GameEntry
*/
int main() {
	Scoreboard s (10) ;				// Create a scoreboard object having 10 game entries
	
	// Add 1st Game Entry
	disp_entry (750, "Rob") ;
	s.add (750, "Rob") ;
	disp_SB (s) ;
	
	// Add 2nd Game Entry
	disp_entry (1105, "Mike") ;
	s.add (1105, "Mike") ;
	disp_SB (s) ;

	// Add 3rd Game Entry
	disp_entry (660, "Anna") ;
	s.add (660, "Anna") ;
	disp_SB (s) ;
	
	// Add 4th Game Entry
	disp_entry (720, "Mike") ;
	s.add (720, "Paul") ;
	disp_SB (s) ;
	
	// Remove Game Entry at Index 2
	disp_entry (2) ;
	s.remove (2) ;
	disp_SB (s) ;
	
	// Remove Game Entry at Index 0
	disp_entry (0) ;
	s.remove (0) ;
	disp_SB (s) ;
	
//	Write code to add more entries until the SB is full
//	Add an entry that should go somewhere in the middle of the SB
//	Verify that the last entry is removed

//	Write code that attempts to remove an entry at an invalid index
//	Verify that an error message is displayed.
	
    return EXIT_SUCCESS;
}
