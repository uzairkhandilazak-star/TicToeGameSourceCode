#include "FileManager.h"
#include <iostream>
#include <fstream>

using namespace std;

// Saves the winner name into scores.txt file
void FileManager::saveWinner(string winner)
{
    try
    {
        // Open file in append mode so old records are not deleted
        ofstream file("scores.txt", ios::app);

        // Check if file opened successfully
        if(!file)
            throw runtime_error("Could not open scores.txt");

        // Write winner name into file
        file << winner << endl;

        file.close();
    }
    catch(exception& e)
    {
        cout << e.what() << endl;
    }
}

// Displays all previous winners in console mode
void FileManager::showHistory()
{
    try
    {
        // Open scores file for reading
        ifstream file("scores.txt");

        // Check if file exists
        if(!file)
            throw runtime_error("Could not open scores.txt");

        string winner;

        cout << "\n===== Match History =====\n";

        // Read and display each winner name
        while(getline(file, winner))
        {
            cout << winner << endl;
        }

        file.close();
    }
    catch(exception& e)
    {
        cout << e.what() << endl;
    }
}

// Returns match history as a string for GUI display
string FileManager::getHistory()
{
    ifstream file("scores.txt");

    // If file does not exist
    if(!file)
    {
        return "No history found.";
    }

    string winner;
    string history = "";

    // Read all winners from file
    while(getline(file, winner))
    {
        history += winner + "\n";
    }

    file.close();

    // If file is empty
    if(history.empty())
    {
        history = "No matches played.";
    }

    return history;
}
