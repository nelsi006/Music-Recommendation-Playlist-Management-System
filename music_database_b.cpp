// This program displays a menu to the user and allows them to interact with a music database.
// This menu displays options of adding songs, viewing all songs, getting recommendations,
// updating the users preferences, and exiting the program.
// Nelsi Valdovinos-Lemus
// CSCI-41 Spring 2025
#include <iostream>
#include <string>
#include "music_b.h"
#include "manager.h"
#include "music_queue.h"  // This include is important
#include "hash_table_d.h" // This include is also important

using namespace std;

const int MAX_SONGS = 50;
void displayMenu()
{
    cout << string(120, '-');
    cout << "\nChoose your option!" << endl;
    cout << "1. Add Song to Playlist\n";
    cout << "2. Display (sub menu)\n";
    cout << "3. Get Recommendations\n";
    cout << "4. Update Preference\n";
    cout << "5. Remove (sub menu)\n";
    cout << "6. Sort Playlist\n";
    cout << "7. Search (sub menu)\n";
    cout << "8. Other Playlists\n";
    cout << "9. View Recently Added songs\n";
    cout << "10. Exit\n";
}

// Replacing for hash table approach
void addSong(Song *&songDatabase, RecentMusicQueue &recentSongs, int &numSongs, 
             ArtistHashTable &artistTable, GenreHashTable &genreTable)
{
   
    string title, artist, genre;
    int popularity;

    cout << "Let's Add a New song to your Playlist!\n";
    cout << "Enter song title: ";
    getline(cin, title);
    cout << "Enter artist name: ";
    getline(cin, artist);
    cout << "Enter genre: ";
    getline(cin, genre);

    popularity = errorHandling("Enter popularity (1-100): ", 1, 100, 
                              "Invalid. Please enter a number between 1 and 100.");

    Song newSong(title, artist, genre, popularity);

    // Hash tables
    artistTable.insert(newSong);
    genreTable.insert(newSong);

    // Add to main database
    Song *newDatabase = new Song[numSongs + 1];
    for (int i = 0; i < numSongs; i++)
    {
        newDatabase[i] = songDatabase[i];
    }
    newDatabase[numSongs] = newSong;

    delete[] songDatabase;
    songDatabase = newDatabase;
    numSongs++;

    // Add to recent songs queue
    recentSongs.Enqueue(newSong);

}

// Custom function to remove a song and update the recent songs queue
void removeSongAndUpdateQueue(Song *&songDatabase, int &numSongs, RecentMusicQueue &recentSongs)
{
    if (numSongs == 0)
    {
        cout << "No songs to remove.\n";
        return;
    }

    int index = errorHandling("Enter song number to remove (1-" + to_string(numSongs) + "): ",
                              1, numSongs, "Invalid input. Removal not available.") -
                1;

    if (index >= 0 && index < numSongs)
    {
        // Store the title of the song to be removed
        string titleToRemove = songDatabase[index].getTitle();

        Song *newDatabase = new Song[numSongs - 1];

        // Copy all songs except the removed one
        for (int i = 0, j = 0; i < numSongs; i++)
        {
            if (i != index)
            {
                newDatabase[j++] = songDatabase[i];
            }
        }

        delete[] songDatabase;
        songDatabase = newDatabase;
        numSongs--;

        // Also remove the song from the recent songs queue
        recentSongs.RemoveSongByTitle(titleToRemove);

        cout << "Song removed successfully.\n";
    }
    else
    {
        cout << "Invalid song number. Removal is now cancelled.\n";
    }
}

// New function to remove song sub-menu
void handleRemoveSongMenu(Song *&songDatabase, int &numSongs, RecentMusicQueue &recentSongs, 
                          ArtistHashTable &artistTable, GenreHashTable &genreTable)
{
    int choice = 0;
    
    do {
        cout << "\n----- Remove Song Menu -----\n";
        cout << "1. Remove by Song Number\n";
        cout << "2. Remove by Artist\n";
        cout << "3. Remove by Genre\n";
        cout << "4. Return to Main Menu\n";
        cout << "Enter your choice: ";
        
        choice = errorHandling("Enter your choice (1-4): ", 1, 4,
                              "Invalid choice. Please enter a number between 1 and 4.");
        
        string artistName, genreName;
        
        switch (choice) {
            case 1: // Remove by song number (existing functionality)
                removeSongAndUpdateQueue(songDatabase, numSongs, recentSongs);
                break;
                
            case 2: // Remove by artist (hash table)
                Song::displaySongs(songDatabase, numSongs);
                cout << "\nEnter artist name to remove (exact name): ";
                getline(cin, artistName);
                if (artistTable.remove(artistName, songDatabase, numSongs)) {
                    cout << "All songs by artist '" << artistName << "' have been removed.\n";
                }
                break;
                
            case 3: // Remove by genre (hash table)
                Song::displaySongs(songDatabase, numSongs);
                cout << "\nEnter genre name to remove (exact genre): ";
                getline(cin, genreName);
                if (genreTable.remove(genreName, songDatabase, numSongs)) {
                    cout << "All songs in genre '" << genreName << "' have been removed.\n";
                }
                break;
                
            case 4: // Return to main menu
                cout << "Returning to main menu...\n";
                break;
                
            default:
                cout << "Invalid choice. Please try again.\n";
        }
        
    } while (choice != 4);
}

//! For hash table (Proj D)
void handleHashTableMenu(Song *songDatabase, int numSongs, ArtistHashTable &artistTable, GenreHashTable &genreTable);

// New function for display songs sub-menu
void handleDisplaySongsMenu(Song *songDatabase, int numSongs, 
                           ArtistHashTable &artistTable, GenreHashTable &genreTable)
{
    int choice = 0;
    
    do {
        cout << "\n----- Display Songs Menu -----\n";
        cout << "1. Display All Songs\n";
        cout << "2. Display by Artist\n";
        cout << "3. Display by Genre\n";
        cout << "4. Return to Main Menu\n";
        cout << "Enter your choice: ";
        
        choice = errorHandling("Enter your choice (1-4): ", 1, 4,
                              "Invalid choice. Please enter a number between 1 and 4.");
        
        switch (choice) {
            case 1: // Display all songs (existing functionality)
                Song::displaySongs(songDatabase, numSongs);
                break;
                
            case 2: // Display by artist (hash table)
                artistTable.display();
                break;
                
            case 3: // Display by genre (hash table)
                genreTable.display();
                break;
                
            case 4: // Return to main menu
                cout << "Returning to main menu...\n";
                break;
                
            default:
                cout << "Invalid choice. Please try again.\n";
        }
        
    } while (choice != 4);
}

int main()
{
    PlaylistManager playlistManager;
    Song *songDatabase = nullptr;
    int numSongs = 0;      //  Initialize numSongs to 0 to keep track of the number of songs in the database
    int genreChoice = 0;   // Initialize genreChoice store user genre choice
    string userGenre = ""; // Empty string to store user genre
    int choice = '0';      // Initialize choice to 0 for switch statement
    songDatabase = new Song[MAX_SONGS];
    Song::loadSongsFromFile(songDatabase, numSongs);

    // PROJ D Hash Tables
    ArtistHashTable artistTable;
    GenreHashTable genreTable;

    // For inputing data into hash tables
    for (int i = 0; i < numSongs; i++)
    {
        artistTable.insert(songDatabase[i]);
        genreTable.insert(songDatabase[i]);
    }

    RecentMusicQueue recentSongs(100);

    // NEW 4/17/25 PROJ D
    Song::displayAvailableGenres(songDatabase, numSongs);
    cout << "\nChoose your preferred genre by number: ";
    // For infinite loop
    if (!(cin >> genreChoice))
    {
        cin.clear();
        // Discard the invalid input
        cin.ignore(1000, '\n');
        cout << "Invalid input. Setting genre to Hip Hop by default.\n";
        userGenre = "Hip Hop";
    }
    else
    {
        cin.ignore(1000, '\n');

        string *uniqueGenres = new string[numSongs];
        int genreCount = 0;

        for (int i = 0; i < numSongs; i++)
        {
            string currentGenre = songDatabase[i].getGenre();
            bool found = false;

            for (int j = 0; j < genreCount; j++)
            {
                if (uniqueGenres[j] == currentGenre)
                {
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                uniqueGenres[genreCount] = currentGenre;
                genreCount++;
            }
        }
        // Replacement for old switch statement, if statement more flexible
        if (genreChoice >= 1 && genreChoice <= genreCount)
        {
            userGenre = uniqueGenres[genreChoice - 1];
            cout << "You selected: " << userGenre << endl;
        }
        else
        {
            cout << "Invalid selection. Setting genre to Hip Hop by default.\n";
            userGenre = "Hip Hop";
        }
        delete[] uniqueGenres;
    }
    UserProfile user(userGenre); // Have songs go into recent songs queue
    for (int i = numSongs - 1; i >= 0 && numSongs - i < 100; i--)
    {
        recentSongs.Enqueue(songDatabase[i]);
    }
    do
    {
        displayMenu();

        // To not have infinite loop
        choice = errorHandling("Enter your choice (1-11): ", 1, 11,
                               "Invalid choice. Please enter a number between 1 and 11.");
        cout << string(120, '-');
        switch (choice)
        {
        case 1:
            addSong(songDatabase, recentSongs, numSongs, artistTable, genreTable);
            break;
        case 2:
            handleDisplaySongsMenu(songDatabase, numSongs, artistTable, genreTable);
            break;
        case 3: //! PROJECT D
            UserProfile::handleGetRecommendations(songDatabase, numSongs, user);
            break;

        case 4: //! PROJECT D
            UserProfile::updatePreferences(songDatabase, numSongs, user);
            break;
        case 5:
            handleRemoveSongMenu(songDatabase, numSongs, recentSongs, artistTable, genreTable);
            break;
        case 6:
            Song::sortSong(songDatabase, numSongs);
            break;
        case 7:
            Song::searchSong(songDatabase, numSongs, artistTable, genreTable);
            break;
        case 8:
            playlistManager.displayPlaylistMenu(songDatabase, numSongs);
            break;
        case 9:
            recentSongs.DisplayQueue();
            break;
        case 10:
            Song::saveSongsToFile(songDatabase, numSongs);
            cout << "Until Next Time, Goodbye!\n";
            break;
        default:
            cout << "\nError. Please try again.\n";
        }
    } while (choice != 10);
    delete[] songDatabase;
    return 0;
}
