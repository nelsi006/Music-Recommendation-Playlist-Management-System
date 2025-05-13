// Implementation file for the Song and UserProfile classes
// Nelsi Valdovinos-Lemus
#include "music_b.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

// Functions in this file:
// - Song constructor
// - Song::setTitle
// - Song::setArtist
// - Song::setGenre
// - Song::setPopularity
// - UserProfile constructor
// - UserProfile::setPreferredGenre
// - Song::loadSongsFromFile
// - Song::saveSongsToFile
// - Song::removeSong
// - Song::displayAvailableGenres /** PROJECT D */
// - Song::displaySongs
// - UserProfile::getRecommendations
// - UserProfile::handleGetRecommendations /** PROJECT D */
// - UserProfile::updatePreferences /** PROJECT D */
//***********************************************************
// The Song constructor creates a Song object.
// Parameters are title, artist, genre, and popularity
//***********************************************************
Song::Song(string t, string a, string g, int p)
{
    title = t;
    artist = a;
    genre = g;
    setPopularity(p);
    details.title = t; // struct instance
    details.artist = a;
    details.genre = g;
    details.popularity = p;
}
//***********************************************************
// setTitle sets the value of the member variable title (mutulator)
//***********************************************************
void Song::setTitle(string t)
{
    title = t;
}

//***********************************************************
// setGenre sets the value of the member variable genre
//***********************************************************
void Song::setGenre(string g)
{
    genre = g;
}

//***********************************************************
// setPopularity sets the value of popularity and make sure it is between 0 and 100
//***********************************************************
void Song::setPopularity(int p)
{
    if (p >= 0 && p <= 100)
    {
        popularity = p;
    }
    else
    {
        cout << "\nError. Popularity needs to be between 0 and 100\n";
    }
}

//***********************************************************
// UserProfile constructor initializes preferredGenre
//***********************************************************
UserProfile::UserProfile(string g)
{
    preferredGenre = g;
}

//***********************************************************
// setPreferredGenre sets the updated value of preferredGenre
//***********************************************************
void UserProfile::setPreferredGenre(string g)
{
    preferredGenre = g;
}

//***********************************************************
// Reads songs.txt file and creates song objects
//***********************************************************
void Song::loadSongsFromFile(Song *&songDatabase, int &numSongs)
{
    string title, artist, genre;
    int popularity;
    ifstream dataIn;
    dataIn.open("songs_b.txt");
    // Handle errors
    if (!dataIn)
    {
        cout << "\nNo songs in your playlist.\n";
        return;
    }
    // Count number of songs in the file

    int count = 0;
    string line;
    while (getline(dataIn, line))
    {
        count++;
    }
    count = count / 4; // 4 lines per song

    // Allocate memory
    songDatabase = new Song[count];
    dataIn.clear();
    dataIn.seekg(0);

    numSongs = 0;
    while (getline(dataIn, title))
    {
        getline(dataIn, artist);
        getline(dataIn, genre);
        dataIn >> popularity;
        dataIn.ignore();

        songDatabase[numSongs++] = Song(title, artist, genre, popularity);
    }
    dataIn.close();
}

//***********************************************************
// Saves songs to songs.txt file
//***********************************************************

void Song::saveSongsToFile(const Song *songDatabase, int numSongs)
{
    ofstream dataOut;
    dataOut.open("songs_b.txt");
    // Handle errors
    if (!dataOut)
    {
        cout << "\nError. Couldn't save song to file.\n";
        return;
    }
    // Saves songs data to songs.txt file
    for (int i = 0; i < numSongs; i++)
    {
        dataOut << songDatabase[i].getTitle() << endl;
        dataOut << songDatabase[i].getArtist() << endl;
        dataOut << songDatabase[i].getGenre() << endl;
        dataOut << songDatabase[i].getPopularity() << endl;
    }
    dataOut.close();
    cout << "Songs saved successfully!\n";
}

//***********************************************************
// Removes songs
//***********************************************************

void Song::removeSong(Song *&songDatabase, int &numSongs)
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
        cout << "Song removed successfully.\n";
    }
    else
    {
        cout << "Invalid song number. Removal is now cancelled.\n";
    }
}
//***********************************************************
// Displays songs in playlist in nice format
//***********************************************************
void Song::displaySongs(const Song songDatabase[], int numSongs)
{
    cout << "\nCurrent Playlist:\n";
    cout << setw(5) << left << "#"
         << setw(30) << "Title"
         << setw(25) << "Artist"
         << setw(35) << "Genre"
         << "Popularity\n";
    cout << string(100, '*') << endl;
    // all songs data aligned nicely in columns
    for (int i = 0; i < numSongs; i++)
    {
        cout << setw(5) << left << (i + 1) // to add number on left side of songs
             << setw(30) << left << songDatabase[i].getTitle()
             << setw(25) << songDatabase[i].getArtist()
             << setw(35) << songDatabase[i].getGenre()
             << songDatabase[i].getPopularity() << endl;
    }
}
// ***********************************************************
// Gathers "song recommendations" based on user's preferred genre
//***********************************************************

void UserProfile::getRecommendations(const Song *songDatabase, int numSongs) const
{ 
    // Load recommended_songs.txt for recommendations
    Song *mixedSongs = nullptr;
    int mixedSongsCount = 0;
    
    // Load songs from recommended_songs.txt
    ifstream dataIn;
    dataIn.open("recommended_songs.txt");
    
    if (!dataIn)
    {
        cout << "\nCould not open recommendations file. Using main database instead.\n";
        
        // Check if there are any songs in the database
        if (numSongs == 0)
        {
            cout << "\nNo songs in database for recommendations.\n";
            return;
        }

        cout << "\nRecommended songs based on your preferences:\n";
        bool found = false;
        // Search for genre matches then will displays songs with the preferred genre
        for (int i = 0; i < numSongs; i++)
        {
            if (songDatabase[i].getGenre() == preferredGenre)
            {
                cout << "  " << songDatabase[i].getTitle() << " - " << songDatabase[i].getArtist() << endl;
                found = true;
            }
        }
        if (!found)
        {
            cout << "No songs found with your preferred genre.\n";
        }
        return;
    }
    
    // Count number of songs in recommend song file
    int count = 0;
    string line;
    while (getline(dataIn, line))
    {
        count++;
    }
    count = count / 4; // 4 lines per song

    // Allocate memory 
    mixedSongs = new Song[count];
    dataIn.clear();
    dataIn.seekg(0);

    // Read songs from recommended_songs.txt
    string title, artist, genre;
    int popularity;
    mixedSongsCount = 0;
    
    while (getline(dataIn, title))
    {
        getline(dataIn, artist);
        getline(dataIn, genre);
        dataIn >> popularity;
        dataIn.ignore();

        mixedSongs[mixedSongsCount++] = Song(title, artist, genre, popularity);
    }
    dataIn.close();
    
    // Display recommendations 
    cout << "\nRecommended songs based on your preferences:\n";
    bool found = false;
    // Search for genre matches then will displays songs with the preferred genre    
    for (int i = 0; i < mixedSongsCount; i++)
    {
        if (mixedSongs[i].getGenre() == preferredGenre)
        {
            cout << "  " << mixedSongs[i].getTitle() << " - " << mixedSongs[i].getArtist() << endl;
            found = true;
        }
    }
    
    if (!found)
    {
        cout << "No songs found with your preferred genre.\n";
    }
    
    // Clean up
    delete[] mixedSongs;
}

//****************************************************
//! To display available genres PROJECT D
//****************************************************
void Song::displayAvailableGenres(const Song *songDatabase, int numSongs)
{
    if (numSongs == 0)
    {
        cout << "No songs in the database.\n";
        return;
    }

    // Dynamic array for genres
    string *AllGenres = new string[numSongs]; // Maximum possible AllGenres is numSongs
    int genreCount = 0;                       // Initialize genre counter

    // Get all genres
    for (int i = 0; i < numSongs; i++)
    {
        string currentGenre = songDatabase[i].getGenre();
        bool found = false;

        // Check if genre is in list
        for (int j = 0; j < genreCount; j++)
        {
            if (AllGenres[j] == currentGenre)
            {
                found = true;
                break;
            }
        }

        // If not found, add it
        if (!found)
        {
            AllGenres[genreCount] = currentGenre;
            genreCount++;
        }
    }

    // Display genres
    cout << "Available Genres:\n";
    cout << "----------------\n";
    for (int i = 0; i < genreCount; i++)
    {
        cout << (i + 1) << ". " << AllGenres[i] << endl;
    }

    // Clean up
    delete[] AllGenres;
}

//******************************************
//! Function for GetRecommendations /**PROJECT D*/
//******************************************
void UserProfile::handleGetRecommendations(Song *songDatabase, int numSongs, UserProfile &user)
{
    // Display current preference
    cout << "\nCurrent preference: " << user.getPreferredGenre() << endl;
    
    //  Get all unique genres from the database
    string *uniqueGenres = nullptr;
    int genreCount = 0;
    
    // Count genres
    for (int i = 0; i < numSongs; i++) {
        bool isUnique = true;
        for (int j = 0; j < i; j++) {
            if (songDatabase[i].getGenre() == songDatabase[j].getGenre()) {
                isUnique = false;
                break;
            }
        }
        if (isUnique) {
            genreCount++;
        }
    }
    
    // Allocate array for unique genres
    uniqueGenres = new string[genreCount];
    
    // Fill the array with unique genres
    int uniqueIndex = 0;
    for (int i = 0; i < numSongs; i++) {
        bool isUnique = true;
        for (int j = 0; j < i; j++) {
            if (songDatabase[i].getGenre() == songDatabase[j].getGenre()) {
                isUnique = false;
                break;
            }
        }
        if (isUnique) {
            uniqueGenres[uniqueIndex++] = songDatabase[i].getGenre();
        }
    }
    
    // Display available genres
    cout << "\nAvailable Genres:\n";
    cout << "----------------\n";
    for (int i = 0; i < genreCount; i++) {
        cout << (i + 1) << ". " << uniqueGenres[i] << endl;
    }
    
    cout << "\nWould you like to update your preference before getting recommendations? (y/n): ";
    char updateChoice;
    cin >> updateChoice;
    cin.ignore(1000, '\n'); // Clear the newline character
    
    if (tolower(updateChoice) == 'y') {
        // Get user's genre choice
        int genreNum = 0;
        bool validInput = false;
        
        while (!validInput) {
            cout << "Enter the number of the genre you prefer (1-" << genreCount << "): ";
            
            if (!(cin >> genreNum)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            
            cin.ignore(1000, '\n'); // Clear the newline character
            
            if (genreNum < 1 || genreNum > genreCount) {
                cout << "Invalid selection. Please enter a number between 1 and " << genreCount << ".\n";
                continue;
            }
            
            validInput = true;
        }
        
        //Update user preference
        string selectedGenre = uniqueGenres[genreNum - 1];
        user.setPreferredGenre(selectedGenre);
        cout << "Preference updated to: " << selectedGenre << endl;
    }
    
    // Clean up genre array
    delete[] uniqueGenres;
    
    //  Load recommendations from recommended_songs.txt
    
    Song *mixedSongs = nullptr;
    int mixedSongsCount = 0;
    
    ifstream dataIn;
    dataIn.open("recommended_songs.txt");
    
    if (!dataIn) {
        cout << "Could not open recommended_songs.txt. Will use main database for recommendations.\n";
        
        // Display recommendations from main database
        cout << "\nRecommended songs based on your preferences (genre: '" << user.getPreferredGenre() << "'):\n";
        bool found = false;
        
        for (int i = 0; i < numSongs; i++) {
            if (songDatabase[i].getGenre() == user.getPreferredGenre()) {
                cout << "  " << songDatabase[i].getTitle() << " - " << songDatabase[i].getArtist() << endl;
                found = true;
            }
        }
        
        if (!found) {
            cout << "No songs found with your preferred genre in the main database.\n";
        }
        
        return;
    }
    
    // Count songs in recommended_songs.txt
    int count = 0;
    string line;
    while (getline(dataIn, line)) {
        count++;
    }
    count = count / 4; // 4 lines per song
    
    // Reset file pointer to beginning of file
    dataIn.clear();
    dataIn.seekg(0);
    
    // Allocate memory 
    mixedSongs = new Song[count];
    
    // Read songs from file
    string title, artist, genre;
    int popularity;
    
    while (getline(dataIn, title)) {
        getline(dataIn, artist);
        getline(dataIn, genre);
        dataIn >> popularity;
        dataIn.ignore();
        
        mixedSongs[mixedSongsCount++] = Song(title, artist, genre, popularity);
    }
    
    dataIn.close();
    
    // Display recommendations
    cout << "\nRecommended songs based on your preferences (genre: '" << user.getPreferredGenre() << "'):\n";
    bool found = false;
    
    for (int i = 0; i < mixedSongsCount; i++) {
        if (mixedSongs[i].getGenre() == user.getPreferredGenre()) {
            cout << "  " << mixedSongs[i].getTitle() << " - " << mixedSongs[i].getArtist() << endl;
            found = true;
        }
    }
    
    if (!found) {
        cout << "No songs found with your preferred genre in the recommendations database.\n";
        
        // Do main database as backup
        found = false;
        
        for (int i = 0; i < numSongs; i++) {
            if (songDatabase[i].getGenre() == user.getPreferredGenre()) {
                if (!found) cout << "Found matches in main database:\n";
                cout << "  " << songDatabase[i].getTitle() << " - " << songDatabase[i].getArtist() << endl;
                found = true;
            }
        }
        
        if (!found) {
            cout << "No songs found with your preferred genre in main database either.\n";
        }
    }
    
    // Clean up
    delete[] mixedSongs;
}

//***********************************************************
// Have the user update their preferred genre
//***********************************************************

//! Function for updating preference PROJECT D
void UserProfile::updatePreferences(Song *&songDatabase, int &numSongs, UserProfile &user)
{
    // Display available genres first
    Song::displayAvailableGenres(songDatabase, numSongs);

    cout << "\nCurrent preference: " << user.getPreferredGenre() << endl;
    cout << "Choose a new genre by number or enter 0 to type a custom genre: ";
    int genreSelection;

    if (!(cin >> genreSelection))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Preference not updated.\n";
        return;
    }
    
    cin.ignore(1000, '\n'); // Clear the newline character

    // For custom genre entry
    if (genreSelection == 0)
    {
        string customGenre;
        cout << "Enter custom genre name: ";
        getline(cin, customGenre);
        
        if (customGenre.empty()) {
            cout << "Empty genre name. Preference not updated.\n";
            return;
        }
        
        // Update user preference
        user.setPreferredGenre(customGenre);
        cout << "Preference updated to: " << customGenre << endl;
        
        // Check if this genre already exists in the database
        bool genreExists = false;
        for (int i = 0; i < numSongs; i++) {
            if (songDatabase[i].getGenre() == customGenre) {
                genreExists = true;
                break;
            }
        }
        
        // If genre doesn't exist, add a temp song
        if (!genreExists) {
            try {
                // Create a new array with one more slot
                Song *newDatabase = new Song[numSongs + 1];
                
                // Copy existing songs
                for (int i = 0; i < numSongs; i++) {
                    newDatabase[i] = songDatabase[i];
                }
                
                // Add a temp song with the custom genre
                newDatabase[numSongs] = Song(
                    "Custom Genre Example", 
                    "Various Artists", 
                    customGenre, 
                    50
                );
                
                // Replacing old 
                delete[] songDatabase;
                songDatabase = newDatabase;
                numSongs++;
                
            } catch (const std::exception& e) {
                cout << "Error adding placeholder song: " << e.what() << endl;
            }
        }
        
        return;
    }
    
    // For selecting from existing genres
    // Create array for custom genres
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

    // Check if selection is valid
    if (genreSelection >= 1 && genreSelection <= genreCount)
    {
        string selectedGenre = uniqueGenres[genreSelection - 1];
        user.setPreferredGenre(selectedGenre);
        cout << "Preference updated to: " << selectedGenre << endl;
    }
    else
    {
        cout << "Invalid selection. Preference not updated.\n";
    }

    delete[] uniqueGenres; // Clean up
}

//****************************************
// Function for error handling
//****************************************
int errorHandling(const string &prompt, int minValue, int maxValue,
                  const string &errorMessage)
{
    int input;
    bool validInput = false;

    do
    {
        cout << prompt;

        if (!(cin >> input))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << errorMessage << endl;
            continue;
        }

        cin.ignore(1000, '\n'); // Clear the newline character

        if (input < minValue || input > maxValue)
        {
            cout << "Please enter a value between " << minValue << " and " << maxValue << "." << endl;
        }
        else
        {
            validInput = true;
        }

    } while (!validInput);

    return input;
}
