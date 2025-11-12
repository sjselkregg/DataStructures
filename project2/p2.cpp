/*
	Course:			CPSC 237-020
	File Name: 		p2.cpp
	Created By: 	Sam Selkregg
	Last Modified:	28-Oct-2024
	Purpose:		Program to run the operations as specified in Project 2. Program will read in a text file containing a list of transactions. It will then output these transactions to the user in a formatted table. In addition, it will print a portfolio of the held stocks, the price paid for these stocks and their average value. It will also print an advisory table showing shares that remain of the most recently purchased stocks.
	Resource:		(iostream, standard IO library), (fstream, standard library to handle IO with files), (string, standard library to handle functionality with strings), (iomanip, standard library to manipulate output in table format), (vector, standard library to provide vector functionality)
*/
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
using namespace std;

class Transaction{
    private:
        int date = 0;                   //the date of the transaction
        string tag = "";                //the tag of the stock associated with the transaction
        char action;                    //the action taken during the transaction
        int numShares = 0;              //the shares associated with this transaction
        double price = 0.0;             //the price of the shares of this transaction
    public:
        /*
            Function:      CONSTRUCTOR
            Purpose:       creates an instance of a transaction
            Parameters:    N/A
            Returns:       N/A
        */
        Transaction() {};       
        /*
            Function:      readTransaction
            Purpose:       reads data from a file into a single transaction & detects for invalid file formats
            Parameters:    ifstream &inFile, the file stream that data will be read from
            Returns:       N/A
        */
        void readTransaction(ifstream &inFile){
            if(!((inFile >> date >> tag >> action >> numShares >> price)||inFile.eof())){       //conditional will execute if the input stream is invalid, will ignore invalid input if it is the end of the file
                cerr << "Error, this file is written in an invalid format for this program. Terminating Immediately." << endl;  
                exit(EXIT_FAILURE);     //terminate program
            }    
        }

        /*
            Function:      getDate
            Purpose:       getter for the date of a transaction
            Parameters:    N/A
            Returns:       date: the date of the transaction
        */
        int getDate() const{
            return date;
        }

        /*
            Function:      getDate
            Purpose:       getter for the tag of a transaction
            Parameters:    N/A
            Returns:       tag: the tag of the transaction
        */
        string getTag() const{
            return tag;
        }

        /*
            Function:      getAction
            Purpose:       getter for the action of a transaction
            Parameters:    N/A
            Returns:       action: the action of the transaction
        */
        char getAction() const{
            return action;
        }

        /*
            Function:      getNumShares
            Purpose:       getter for the number of shares of a transaction
            Parameters:    N/A
            Returns:       numShares: the number of shares of a transaction
        */
        int getNumShares() const{
            return numShares;
        }
        /*
            Function:      removeShares
            Purpose:       setter to remove shares from a transaction
            Parameters:    x: how many shares you want to remove
            Returns:       N/A
        */
        void removeShares(int x){
            numShares = numShares - x;
        }
        /*
            Function:      getPrice
            Purpose:       getter for the price of a transaction
            Parameters:    N/A
            Returns:       the price of the transaction
        */
        double getPrice() const{
            return price;
        }
};

class Portfolio{

    public:    

    /*
            Function:      CONSTRUCTOR
            Purpose:       Creates an instance of a portfolio
            Parameters:    N/A
            Returns:       N/A
        */
    Portfolio() {};

    vector<Transaction> history;        //vector storing transaction data
    vector<Transaction> liveHistory;    //transaction history that will be updated to reflect sells
    /*
            Function:      readFile
            Purpose:       reads our transaction file and stores all transaction data in a vector
            Parameters:    inFile, the file we are reading data from
            Returns:       N/A
        */
    void readFile(ifstream &inFile) {
        inFile.clear();                 //clear file flags
        inFile.seekg(0);                //set file pointer to beginning of file
        string header;                  //variable to store the header (for skipping)
        getline(inFile, header);        // Skip the header line

        Transaction addition;           //instance of a transaction  
    
        while (!inFile.eof()) {
            addition.readTransaction(inFile);   //fill this instance of the transaction
            history.push_back(addition);        //store this instance in the transaction history
            liveHistory.push_back(addition);    //store this instance in the live transaction history
        }
        history.pop_back(); //handles extra transaction issue (without final transaction stored twice)
        liveHistory.pop_back(); 
    }
    
    /*
            Function:      printHistory
            Purpose:       prints all of our transactions to the user in table format
            Parameters:    N/A
            Returns:       N/A
    */
    void printHistory() const{
        cout << endl;
        cout << "All Transactions:" << endl;
        cout << left << setw(10) << "Date" << setw(10) << "Stock" << setw(7) << "Type" << setw(10) << "#Shares" << "Price ($)" << endl;
        cout << setfill('-') << setw(50) << '-'  << setfill(' ') << endl;
        cout << left;
        for(int i = 0; i < history.size(); i++){
            cout << setw(10) << history[i].getDate() << setw(10);
            cout << history[i].getTag() << setw(7);
            cout << history[i].getAction() << setw(10);
            cout << history[i].getNumShares();
            cout << fixed << setprecision(2) << history[i].getPrice() << endl;
        }
    }

    struct OwnedStock{              //struct to keep track of owned stock in a portfolio
        string tag = "";            //the tag of the stock
        int shares = 0;             //the shares we have of this stock
        double pricePaid = 0.0;     //the price we paid for the stock
    };

    vector<OwnedStock> owned;       //vector of our owned stocks

    /*
            Function:      buildPortfolio
            Purpose:       uses our transaction history and OwnedStock to build elements of our portfolio & build liveHistory to keep record of which shares we have in our portfolio
            Parameters:    N/A
            Returns:       N/A
    */
    void buildPortfolio(){
        for(int i = 0; i < history.size(); i++){    //walk through and process our transaction history
            OwnedStock thisStock;
            bool flag = false;      //flag used to see if we did anything with a transaction

            for(int j=0; j<owned.size(); j++){      //check to see if we have any owned stocks
                if(owned[j].tag==history[i].getTag()){          //WE HAVE A MATCH
                    if(history[i].getAction()=='b'||history[i].getAction()=='B'){       //buying more shares of a stock we have
                        owned[j].shares += history[i].getNumShares();                   //add to our shares
                        owned[j].pricePaid += history[i].getNumShares() * history[i].getPrice();    //add to our price we paid 
                        flag = true;            //set flag to true to signal conditionals
                    }
                    if(history[i].getAction()=='s'||history[i].getAction()=='S'){   //selling a stock we have
                        owned[j].shares -= history[i].getNumShares();   //get rid of shares
                        if(owned[j].shares < 0){        
                            owned.erase(owned.begin() + j);     //remove stock if no more shares
                        }
                        int sharesToSell = history[i].getNumShares();       //shares we are going to sell
                       
                            for(int k=i; k>=0; k--){    //walk back and sell shares we bought and update live history
                                if(sharesToSell>0){
                                    if(owned[j].tag==liveHistory[k].getTag()&&(liveHistory[k].getAction()=='b'||liveHistory[k].getAction()=='B')){      //we are at a previous buy
                                        if(sharesToSell>=liveHistory[k].getNumShares()){
                                            owned[j].pricePaid -= (liveHistory[k].getNumShares()*liveHistory[k].getPrice());
                                            sharesToSell -= liveHistory[k].getNumShares();      //update how many shares we have to sell
                                            liveHistory.erase(liveHistory.begin() + k);         //remove the element we sold from live history
                                        }else if(sharesToSell<liveHistory[k].getNumShares()){   //if we have less shares to sell than what the stock has left
                                            owned[j].pricePaid -= (sharesToSell * liveHistory[k].getPrice());   
                                            liveHistory[k].removeShares(sharesToSell);  //remove shares that we sold
                                            sharesToSell = 0;   
                                        }
                                        
                                    }
                                }
                            }
                        flag = true;        //update flag for conditionals
                    }
                }
            }

            if(owned.empty()&&(history[i].getAction()=='b'||history[i].getAction()=='B')){      //if we have none of this stock & we are buying a stock, add the stock
                thisStock.tag = history[i].getTag();     //set the tag of this stock   
                thisStock.shares = history[i].getNumShares();   //set the number of shares of this purchase
                thisStock.pricePaid = history[i].getPrice() * history[i].getNumShares();    //how much we paid for this transaction
                owned.push_back(thisStock);     //add this stock to our owned stocks
                flag = true; //change flag to signal our conditional
            }

            if(!owned.empty()&&(flag==false)){  //if we have no stocks & we are buying a stock, add the stock
                thisStock.tag = history[i].getTag();    //set the tag
                thisStock.shares = history[i].getNumShares();   //set the number of shares
                thisStock.pricePaid = history[i].getPrice() * history[i].getNumShares();    //set the price we paid
                owned.push_back(thisStock);     //push back the stock
            }
        }
    }

    /*
        Function:      printPortfolioV2
        Purpose:       Uses our owned stocks and liveHistory which was built by buildPortfolio to calculate our final averages, and display the portfolio to the user in proper table format
        Parameters:    N/A
        Returns:       N/A
    */
    void printPortfolioV2(){
        cout << endl << "Portfolio:" << endl;
        cout << left << setw(14) << "Stock:" << setw(14) <<  "#Shares:"  << setw(20) << "Price Paid ($): " << "Avg Price ($): " << endl;
        cout << setfill('-') << setw(60) << '-' << setfill(' ') << endl;
        for(int i = 0; i < owned.size(); i++){              //go through stocks that we own
            int shareTotal = 0;
            double pricePaid = 0.0;
            vector<double> averagePrice;                //vector to store our price of each stock to process the average
            vector<int> shareRecord;                    //parallel vector to store our shares of each stock to process the average
            for(int k = liveHistory.size(); k>=0; k--){         //find all matches of our buys still remaining in live history
                if(owned[i].tag==liveHistory[k].getTag()&&(liveHistory[k].getAction()=='b'||liveHistory[k].getAction()=='B')){      //we found a buy
                    double thisPrice = 0.0;         //instance variable to push onto the vector
                    double theseShares = 0;         //instance variable to push onto the vector
                    shareTotal += liveHistory[k].getNumShares();       //add to our total shares
                    pricePaid += liveHistory[k].getPrice()*liveHistory[k].getNumShares();       //add to our total price paid
                    thisPrice = liveHistory[k].getPrice();      //get this price for the vector
                    theseShares = liveHistory[k].getNumShares();    //get the number of shares for the vector
                    averagePrice.push_back(thisPrice);         //add instance variables to vectors
                    shareRecord.push_back(theseShares);
                }
            }
            double sum = 0.0, average = 0.0;
            for(int j = 0; j<averagePrice.size(); j++){
                sum += (averagePrice[j]*shareRecord[j]);    //calculate sum for average based on shares bought at their respective price
            }
            average = sum/shareTotal;   //calculate average
            cout << left << fixed << setprecision(2) << setw(14) << owned[i].tag << setw(14) << shareTotal << setw(20) << pricePaid << average << endl;
        }
    }

    

    struct advisoryData { 
            string tag = "";             //the tag of our last transaction
            int sharesLeftofThis = 0;   //shares left of our last transaction
            int shareTotal = 0;         //our total owned shares of this stock if needed
            int date = 0;               //the date of our last transaction
            double lastPrice = 0.0;       //the price of our last transaction
    };
    
    vector<advisoryData> advisoryT; //vector holding our advisory data
    
    /*
            Function:      buildAdvisory
            Purpose:       uses our transaction history & advisoryData to build elements of our Advisory table
            Parameters:    N/A
            Returns:       N/A
    */
    void buildAdvisory(){
        for(int i = 0 ; i < owned.size(); i++){     //walk through our owned stocks to find stocks we hold
            advisoryData thisData;              //create an instance of advisory data for the vector
            thisData.tag = owned[i].tag;        //save the tag
            thisData.shareTotal = owned[i].shares;  //update the shares we own
            advisoryT.push_back(thisData);      //push this onto the vector
            for(int j = history.size() - 1; j >= 0; j--){   
                if((advisoryT[i].tag==history[j].getTag())&&((history[j].getAction()=='B')||history[j].getAction()=='b')){    //this is the last tag we bought
                    advisoryT[i].sharesLeftofThis = history[j].getNumShares();  //set the shares we have left of this tag
                    advisoryT[i].date = history[j].getDate();           //this is the date of the transaction
                    advisoryT[i].lastPrice = history[j].getPrice();     //the last price

                    for(int k = j+1; k<history.size();k++){ //HANDLE CASES WHERE THE LAST PURCHASED STOCK IS STILL AVAILABLE
                        if(advisoryT[i].tag==history[k].getTag()){      
                            advisoryT[i].sharesLeftofThis -= history[k].getNumShares();     //sell shares left of this stock
                        }
                        
                    }
                    
                    if(advisoryT[i].sharesLeftofThis<=0){    //HANDLE CASES WHERE WE SOLD ALL OF THE LAST PURCHASED TRANSACTION       
                        for(int i = 0; i < owned.size(); i++){              //go through stocks that we own
                            for(int k = liveHistory.size(); k>=0; k--){         //find the last buy still existing in the liveHistory
                                if(advisoryT[i].tag==liveHistory[k].getTag()&&(liveHistory[k].getAction()=='b'||liveHistory[k].getAction()=='B')){
                                    advisoryT[i].date = liveHistory[k].getDate();
                                    advisoryT[i].sharesLeftofThis = liveHistory[k].getNumShares();
                                    advisoryT[i].lastPrice = liveHistory[k].getPrice();
                                    break;  
                                }
                            }
                        }
                    }
                    break;      //exit loop to proceed with our next stock
                }
                
            }
        }
    }


    /*
            Function:      printAdvisory
            Purpose:       prints our advisory data in table format to the user. Uses setw, setprecision & setfill for formatting
            Parameters:    N/A
            Returns:       N/A
    */
    void printAdvisory() const{
        cout << endl << "Advisory Table (Latest Unsettled Stock):" << endl;
        cout << left << setw(14) << "Stock: " << setw(14) <<  "Date: "  << setw(20) << "#Unsold Shares: " << "Share Price: " << endl;
        cout << setfill('-') << setw(60) << '-' << setfill(' ') << endl;
        for(int i = 0; i < advisoryT.size(); i++){
            cout << left << fixed << setprecision(2) << setw(14) << advisoryT[i].tag << setw(14) << advisoryT[i].date << " ";
            cout << setw(20) << advisoryT[i].sharesLeftofThis << advisoryT[i].lastPrice << endl;
        }
        cout << endl;
    }
    
};

/*
            Function:      main
            Purpose:       Contains as Dr. Hussain says, "The Business Logic" of our program. These are the functions that are called to run the program.
            Parameters:    N/A
            Returns:       0 - a successful exit
    */
int main() {
    ifstream input;                     //input file stream variable
    input.open("Transactions.txt");     //open our data file

    Portfolio p;                        //create portfolio instance
    p.readFile(input);                  //read our input
    p.printHistory();                   //print transaction history in table format

    p.buildPortfolio();                 //build elements to our portfolio
    p.printPortfolioV2();                 //print portfolio in table format

    p.buildAdvisory();                  //build elements to our advisory table
    p.printAdvisory();                  //print advisory table in table format



    input.close();                      //close our input file

    return 0;                           //exit success
}



