#include <string>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
//program
// input a set amount of games
// have the games fight to the death in a round based system
// choose at random what game to play
// have preset option for set games to play
// have a random option for random games to play
void menu();
void sleep(); // waits for user input so that the user gets a chance to read the output
int getChoice(int low, int high);
void customChoice(); 
void storyMode();
void heroShooterGames();
void battleRoyaleGames();
void fightingGames();
void randomGames();
void gameFight(string games[], int numGames);



int main()
{
    int gamesAmount;
    cout << "Welcome to the Game of Games!" << endl;
    menu();
    switch (getChoice(1, 7))
    {
        case 1:
            storyMode();
            break;
        case 2:
            heroShooterGames();
            break;
        case 3:
            battleRoyaleGames();
            break;
        case 4:
            fightingGames();
            break;
        case 5:
            randomGames();
            break;
        case 6:
            customChoice();
            break;
        case 7:
            cout << "Exiting the Game of Games!" << endl;
            break;
    }


    
    return 0;
}
void sleep()
{
    cout << "Press Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get(); 
}

void menu()
{
    cout << "Please select a game mode: " << endl;
    cout << "1. Story Mode" << endl;
    cout << "2. Hero Shooter Games" << endl;
    cout << "3. Battle Royale Games" << endl;
    cout << "4. Fighting Games" << endl;
    cout << "5. Random Games" << endl;
    cout << "6. Custom Games" << endl;
    cout << "7. Exit" << endl;
}
int getChoice(int low, int high)
{
    int choice;
    do
    {
        cout << "Please enter a number " << low << "-" << high << ": ";
        cin >> choice;
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That's not a number!" << endl;
            choice = low - 1; //reset choice to low - 1 so the do while loop continues and theres never a number in choice that can break out of the loop conditions
        }
        else if (choice < low || choice > high)
        {
            cout << "Invalid input!" << endl;
        }
    }while(choice < low || choice > high);

    return choice;
}


void customChoice()
{
    int gamesAmount;
    cout << "You have selected Custom Games!" << endl;
    cout << "How many games would you like:  ";
    cin >> gamesAmount;
    cout << "You have selected " << gamesAmount << " games." << endl;
    string* customGames = new string[gamesAmount];
    for (int i = 0; i < gamesAmount; i++)
    {
        cout << "Enter the name of game " << i + 1 << ": ";
        getline(cin >> ws, customGames[i]);
    
    }
    gameFight(customGames, gamesAmount);


    delete[] customGames;
    customGames = nullptr;
}

void storyMode()
{
    cout << "You have selected Story Mode!" << endl;
    cout << "In this mode, you will be presented with a series of games to play." << endl;
    cout << "You will have to choose which game to play and then the game will fight to the death!" << endl;
    cout << "Good luck!" << endl;
}
void randomGames()
{
    cout << "You have selected Random Games!" << endl;
    cout << "In this mode, you will be presented with a series of random games to play." << endl;
    cout << "The games will fight to the death!" << endl;
    cout << "Good luck!" << endl;
    cout << "The games are: " << endl;
    string games[] = {"Deadlock", "Overwatch", "Valorant", "Team Fortress 2", "Fortnite", "Apex Legends", "Call of Duty: Warzone", "PUBG", "Street Fighter", "Mortal Kombat", "Tekken", "Super Smash Bros"};
    for (int i = 0; i < 12; i++)
    {
        cout << i + 1 << ". " << games[i] << endl;
    }
}
void heroShooterGames()
{
    //preset games to play
    cout << "Hero shooter games" << endl;
    cout << "1. Deadlock" << endl;
    cout << "2. Overwatch" << endl;
    cout << "3. Valorant" << endl;
    cout << "4. Team Fortress 2" << endl;
}
void battleRoyaleGames()
{
    //preset games to play
    cout << "Battle Royale games" << endl;
    cout << "1. Fortnite" << endl;
    cout << "2. Apex Legends" << endl;
    cout << "3. Call of Duty: Warzone" << endl;
    cout << "4. PUBG" << endl;
}
void fightingGames(){

    //preset games to play
    cout << "Fighting games" << endl;
    cout << "1. Street Fighter" << endl;
    cout << "2. Mortal Kombat" << endl;
    cout << "3. Tekken" << endl;
    cout << "4. Super Smash Bros" << endl;
}


void gameFight(string games[], int numGames)
{
    if (numGames <= 0)
    {
        cout << "No games were entered." << endl;
        return;
    }

    srand(static_cast<unsigned int>(time(nullptr)));

    vector<string> remaining(games, games + numGames);

    cout << "The games are: " << endl;
    for (int i = 0; i < remaining.size(); i++)
    {
        cout << i + 1 << ". " << remaining[i] << endl;
    }

    cout << "The games will now fight to the death!" << endl;

    while (remaining.size() > 1)
    {
        vector<string> nextRound;

        for (int i = 0; i + 1 < remaining.size(); i += 2)
        {
            cout << remaining[i] << " vs " << remaining[i + 1] << endl;
            sleep(); // Wait for user input before proceeding to the next match

            int winnerIndex = (rand() % 2 == 0) ? i : i + 1;
            int loserIndex = (winnerIndex == i) ? i + 1 : i;

            cout << "Winner: " << remaining[winnerIndex] << endl;
            cout << remaining[loserIndex] << " is eliminated!" << endl;
            sleep();
            nextRound.push_back(remaining[winnerIndex]);
        }

        // An odd number of games receives an automatic bye.
        if (remaining.size() % 2 != 0)
        {
            cout << remaining.back() << " advances automatically." << endl;
            nextRound.push_back(remaining.back());
        }

        remaining = nextRound;
    }

    cout << "Champion: " << remaining[0] << endl;
}