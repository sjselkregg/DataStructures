/*
	Course: 	CPSC 237-020
*	File:		WordData.cpp
	Created By:	Sam Selkregg
	Last Updated: 7-Oct-2024
	Purpose: 	Implementation file for WordData.h which was provided by Dr. Hussain on D2L
	Resource:	(iostream, standard IO library), ("WordData.h", header file for this class provided by Dr. Hussain),
				(string, provides string functionality)
	
*/
#include <iostream>
#include "WordData.h"
#include <string>

using namespace std;
	
	/*****************************************************************/
  /*    Function name:   constructor                               */
  /*    Description:     Will construct a default word data object.*/
  /*                     Default values are an empty string, and   */
  /*                     zero as the count.		  				   */
  /*    Parameters (In): string wrd - Word to be placed in object  */
  /*                     int cnt - Value to be placed in counter   */
  /*    Return Value:    none                                      */
  /*****************************************************************/  
	WordData::WordData(string wrd, int cnt){
		word = wrd;
		count = cnt;
	}

  //SETTERS
  /*****************************************************************/
  /*    Function name:   setWord                                   */
  /*    Description:     Will set the object's string.             */
  /*    Parameters (In): string wrd - Word to be placed in object  */
  /*    Return Value:    none                                      */
  /*****************************************************************/
  void WordData::setWord(string wrd){
	  word = wrd;
  }

  /*****************************************************************/
  /*    Function name:   setCount                                  */
  /*    Description:     Will set the occurence counter.           */
  /*    Parameters (In): int cnt - Value to be placed in counter   */
  /*    Return Value:    none                                      */
  /*****************************************************************/
  void WordData::setCount(int cnt){
	  count = cnt;
  }

  /*****************************************************************/
  /*    Function name:   setWordData                               */  
  /*    Description:     Will set both the object's string and the */
  /*                     object's occurence count.                 */
  /*    Parameters (In): string wrd - Word to be placed in object  */
  /*                     int cnt - Value to be placed in counter   */
  /*    Return Value:    none                                      */
  /*****************************************************************/
  void WordData::setWordData(string wrd, int cnt){
	  word = wrd;
	  count = cnt;
  }

  //GETTERS
  /*****************************************************************/
  /*    Function name:   getWord                                   */
  /*    Description:     Will retrieve the object's string.        */
  /*    Parameters:      none                                      */
  /*    Return Value:    string                                    */
  /*****************************************************************/
  string WordData::getWord() const {
	  return word;
  }

  /*****************************************************************/
  /*    Function name:   getCount                                  */
  /*    Description:     Will retrieve the occurence counter.      */
  /*    Parameters:      none                                      */
  /*    Return Value:    int                                       */
  /*****************************************************************/  
  int WordData::getCount() const {
	  return count;
  }
  
  /*****************************************************************/
  /*    Function name:   operator ++                               */
  /*    Description:     Will increment the occurrence counter.    */
  /*    Parameters (In):      int inc - Value to be incremented by      */
  /*    Return Value:    none                                      */
  /*****************************************************************/
  WordData WordData::operator++(int){
		WordData current = *this;			//create a reference to the current word data object
		count = count + 1;					//increase the count by 1
		return current;						//return current object prior to count increase (due to postincrement)
  }

