#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>

using namespace std;

// This class handles file operations
class FileManager
{
public:

    // Saves winner name into scores.txt
    static void saveWinner(string winner);

    // Displays match history in console mode
    static void showHistory();

    // Returns match history as a string for GUI display
    static string getHistory();
};

#endif
