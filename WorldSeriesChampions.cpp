// worldseries.cpp
// Reads a list of team names and a chronological list of World Series
// winners (1903-2012) into vectors, displays the team list, then lets
// the user look up how many times a chosen team has won.

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
using namespace std;

// Function Prototypes
void getTeams(string fileName, vector<string> &teamList);
int findWinner(string teamName, const vector<string> &winnersList);

int main()
{
    vector<string> teams;
    vector<string> winners;

    getTeams("Teams.txt", teams);
    getTeams("WorldSeriesWinners.txt", winners);

    cout << "World Series Winning Teams (1903-2012)\n";
    cout << "---------------------------------------\n";
    for (const string &team : teams)
        cout << team << endl;

    string teamName;
    cout << "\nEnter a team name to see how many times they won the "
         << "World Series,\nor enter \"quit\" to end the program.\n";

    cout << "Team name: ";
    getline(cin, teamName);

    while (teamName != "quit")
    {
        int wins = findWinner(teamName, winners);
        cout << teamName << " won the World Series " << wins << " time(s) "
             << "between 1903 and 2012.\n";

        cout << "\nTeam name (or \"quit\" to end): ";
        getline(cin, teamName);
    }

    cout << "Program ended.\n";
    return 0;
}

//******************************************************************
// getTeams opens fileName, verifies it opened correctly, and reads *
// each line into teamList using push_back().                      *
//******************************************************************
void getTeams(string fileName, vector<string> &teamList)
{
    ifstream inFile;
    inFile.open(fileName);

    if (!inFile)
    {
        cout << "Error opening file: " << fileName << endl;
        exit(1);
    }

    string line;
    while (getline(inFile, line))
    {
        if (!line.empty())
            teamList.push_back(line);
    }

    inFile.close();
}

//******************************************************************
// findWinner uses a range-based for loop to count how many times   *
// teamName appears in winnersList.                                  *
//******************************************************************
int findWinner(string teamName, const vector<string> &winnersList)
{
    int count = 0;

    for (const string &winner : winnersList)
    {
        if (winner == teamName)
            count++;
    }

    return count;
}
