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
    cout << "2. View All Songs\n";
    cout << "3. Get Recommendations\n";
    cout << "4. Update Preference\n";
    cout << "5. Remove Song\n";
    cout << "6. Sort Playlist\n";
    cout << "7. Search Playlist\n";
    cout << "8. Other Playlists\n";
    cout << "9. View Recently Added songs\n";
    cout << "10. Hash Table \n"; // PROJ D
    cout << "11. Exit\n";
    cout << "Enter your choice (1-11): ";
}

void addSong(Song *&songDatabase, RecentMusicQueue &recentSongs, int &numSongs, ArtistHashTable &artistTable, GenreHashTable &genreTable)
{
    Song *newData = new Song[numSongs + 1];

    for (int i = 0; i < numSongs; i++)
    {
        newData[i] = songDatabase[i];
    }

    string title = "";
    string artist = "";
    string genre = "";
    int popularity = 0;

    cout << "Lets Add a New song to your Playlist!\n";
    cout << "Enter song title: ";
    getline(cin, title);
    cout << "Enter artist: ";
    getline(cin, artist);
    cout << "Enter genre: ";
    getline(cin, genre);

    do
    {
        cout << "Enter popularity (1-100): ";

        // To not have a infinite loop
        if (!(cin >> popularity))
        {
            cin.clear();
            // Discard invalid input
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number between 1 and 100.\n";
            continue; // Skip loop and prompt user again
        }

        // Clear newline character
        cin.ignore(1000, '\n');

    } while (popularity < 1 || popularity > 100);

    Song newSong(title, artist, genre, popularity);
    newData[numSongs] = newSong;
    // Add new song to recent songs queue
    recentSongs.Enqueue(newSong);

    // Hash tables
    artistTable.insert(newSong);
    genreTable.insert(newSong);

    cout << "Song added successfully!\n";
    delete[] songDatabase;
    songDatabase = newData;
    numSongs++;
}

// Custom function to remove a song and update the recent songs queue
void removeSongAndUpdateQueue(Song *&songDatabase, int &numSongs, RecentMusicQueue &recentSongs)
{
    if (numSongs == 0)
    {
        cout << "No songs to remove.\n";
        return;
    }

    cout << "Enter song number to remove (1-" << numSongs << "): ";
    int index;

    // For Infinite loop
    if (!(cin >> index))
    {
        cin.clear();
        // Discard the invalid input
        cin.ignore(1000, '\n');
        cout << "Invalid input. Removal cancelled.\n";
        return;
    }

    // Clear the newline character
    cin.ignore(1000, '\n');

    index--; // Adjust for 0-based indexing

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
//! For hash table (Proj D)
void handleHashTableMenu(Song *songDatabase, int numSongs, ArtistHashTable &artistTable, GenreHashTable &genreTable);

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
        if (!(cin >> choice))
        {
            cin.clear();
            // Discard the invalid input
            cin.ignore(1000, '\n');
            cout << "\nInvalid input. Please enter a number.\n";
            continue; // Skip loop and prompt user again
        }
        cout << string(120, '-');
        cin.ignore(1000, '\n'); // Clear newline character
        switch (choice)
        {
        case 1:
            addSong(songDatabase, recentSongs, numSongs, artistTable, genreTable);
            break;
        case 2:
            Song::displaySongs(songDatabase, numSongs);
            break;
        case 3: //! PROJECT D
            UserProfile::handleGetRecommendations(songDatabase, numSongs, user);
            break;

        case 4: //! PROJECT D
            UserProfile::updatePreferences(songDatabase, numSongs, user);
            break;
        case 5:
            removeSongAndUpdateQueue(songDatabase, numSongs, recentSongs);
            break;
        case 6:
            Song::sortSong(songDatabase, numSongs);
            break;
        case 7:
            Song::searchSong(songDatabase, numSongs); // do search sort
            break;
        case 8:
            playlistManager.displayPlaylistMenu(songDatabase, numSongs);
            break;
        case 9:
            recentSongs.DisplayQueue();
            break;
        case 10:
            handleHashTableMenu(songDatabase, numSongs, artistTable, genreTable);
            break;
        case 11:
            Song::saveSongsToFile(songDatabase, numSongs);
            cout << "Until Next Time, Goodbye!\n";
            break;
        default:
            cout << "\nError. Please try again.\n";
        }
    } while (choice != 11);
    delete[] songDatabase;
    return 0;
}
