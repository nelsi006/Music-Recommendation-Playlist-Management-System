#include "hash_table_d.h"
#include <iomanip>

void removeSongsByArtist(Song *&songDatabase, int &numSongs, const string &artistName)
{
    int newSize = 0;

    for (int i = 0; i < numSongs; i++)
    {
        if (songDatabase[i].getArtist() != artistName)
        {
            newSize++;
        }
    }

    // Create array with only songs to keep
    Song *newDatabase = new Song[newSize];
    int newIndex = 0;

    for (int i = 0; i < numSongs; i++)
    {
        if (songDatabase[i].getArtist() != artistName)
        {
            newDatabase[newIndex++] = songDatabase[i];
        }
    }

    // Replace old database with new
    delete[] songDatabase;
    songDatabase = newDatabase;
    numSongs = newSize;

    cout << "Songs by artist '" << artistName << "' have been removed from the main database.\n";
}

// New function to remove songs by genre
void removeSongsByGenre(Song *&songDatabase, int &numSongs, const string &genreName)
{
    int newSize = 0;

    for (int i = 0; i < numSongs; i++)
    {
        if (songDatabase[i].getGenre() != genreName)
        {
            newSize++;
        }
    }

    // Create array with only songs to keep
    Song *newDatabase = new Song[newSize];
    int newIndex = 0;

    for (int i = 0; i < numSongs; i++)
    {
        if (songDatabase[i].getGenre() != genreName)
        {
            newDatabase[newIndex++] = songDatabase[i];
        }
    }

    // Replace old database with new
    delete[] songDatabase;
    songDatabase = newDatabase;
    numSongs = newSize;

    cout << "Songs in genre '" << genreName << "' have been removed from the main database.\n";
}

// Hash functions for ArtistHashTable
int ArtistHashTable::hash1(const string &key) const
{
    int hash = 0;
    for (char c : key)
    {
        hash = (hash * 31 + c) % tableSize;
    }
    return hash;
}

int ArtistHashTable::hash2(const string &key) const
{
    int hash = 0;
    for (char c : key)
    {
        hash = (hash * 17 + c) % tableSize;
    }
    return 7 - (hash % 7);
}

ArtistHashTable::ArtistHashTable() {}

ArtistHashTable::~ArtistHashTable()
{
    for (int i = 0; i < tableSize; i++)
    {
        if (table[i].songHead)
        {
            SongNode *current = table[i].songHead;
            while (current)
            {
                SongNode *next = current->next;
                delete current;
                current = next;
            }
        }
    }
}

void ArtistHashTable::insert(const Song &song)
{
    int index = hash1(song.getArtist());
    int step = hash2(song.getArtist());
    int i = 0;

    while (table[index].occupied && !table[index].deleted && table[index].artistName != song.getArtist())
    {
        i++;
        index = (index + i * step) % tableSize;
    }

    if (!table[index].occupied || table[index].deleted)
    {
        table[index].artistName = song.getArtist();
        table[index].occupied = true;
        table[index].deleted = false;
    }

    SongNode *newNode = new SongNode(song);
    newNode->next = table[index].songHead;
    table[index].songHead = newNode;
}

void ArtistHashTable::search(const string &artistName) const
{
    int index = hash1(artistName);
    int step = hash2(artistName);
    int i = 0;

    while (table[index].occupied)
    {
        if (!table[index].deleted && table[index].artistName == artistName)
        {
            SongNode *current = table[index].songHead;
            cout << "\nSongs by " << artistName << ":\n";
            while (current)
            {
                cout << "- " << current->songData.getTitle() << endl;
                current = current->next;
            }
            return;
        }
        i++;
        index = (index + i * step) % tableSize;
    }
    cout << "\nArtist not found.\n";
}

void ArtistHashTable::display() const
{
    cout << "\nCurrent HashTable (Artists):\n";
    cout << setw(30) << left << "Artist"
         << setw(30) << "Title"
         << setw(25) << "Genre"
         << "Popularity\n";
    cout << string(100, '*') << endl;

    bool foundArtists = false;

    for (int i = 0; i < tableSize; i++)
    {
        if (table[i].occupied && !table[i].deleted)
        {
            foundArtists = true;
            SongNode *current = table[i].songHead;

            // Print each song by this artist
            while (current)
            {
                cout << setw(30) << left << table[i].artistName
                     << setw(30) << current->songData.getTitle()
                     << setw(25) << current->songData.getGenre()
                     << current->songData.getPopularity() << endl;
                current = current->next;
            }
        }
    }

    if (!foundArtists)
    {
        cout << "No artists in the hash table." << endl;
    }
}

// Remove function for ArtistHashTable (now affects the main menu)
bool ArtistHashTable::remove(const string &artistName, Song *&songDatabase, int &numSongs)
{
    int index = hash1(artistName);
    int step = hash2(artistName);
    int i = 0;

    while (table[index].occupied)
    {
        if (!table[index].deleted && table[index].artistName == artistName)
        {
            table[index].deleted = true;

            // Free memory for song nodes
            SongNode *current = table[index].songHead;
            while (current)
            {
                SongNode *next = current->next;
                delete current;
                current = next;
            }
            table[index].songHead = nullptr;

            // Also remove from main database
            removeSongsByArtist(songDatabase, numSongs, artistName);

            return true;
        }
        i++;
        index = (index + i * step) % tableSize;
    }

    cout << "Artist '" << artistName << "' not found.\n";
    return false;
}

// Hash functions for GenreHashTable
int GenreHashTable::hash1(const string &key) const
{
    int hash = 0;
    for (char c : key)
    {
        hash = (hash * 31 + c) % tableSize;
    }
    return hash;
}

int GenreHashTable::hash2(const string &key) const
{
    int hash = 0;
    for (char c : key)
    {
        hash = (hash * 17 + c) % tableSize;
    }
    return 7 - (hash % 7);
}

GenreHashTable::GenreHashTable() {}

GenreHashTable::~GenreHashTable()
{
    for (int i = 0; i < tableSize; i++)
    {
        if (table[i].songHead)
        {
            SongNode *current = table[i].songHead;
            while (current)
            {
                SongNode *next = current->next;
                delete current;
                current = next;
            }
        }
    }
}

void GenreHashTable::insert(const Song &song)
{
    int index = hash1(song.getGenre());
    int step = hash2(song.getGenre());
    int i = 0;

    while (table[index].occupied && !table[index].deleted && table[index].genreName != song.getGenre())
    {
        i++;
        index = (index + i * step) % tableSize;
    }

    if (!table[index].occupied || table[index].deleted)
    {
        table[index].genreName = song.getGenre();
        table[index].occupied = true;
        table[index].deleted = false;
    }

    SongNode *newNode = new SongNode(song);
    newNode->next = table[index].songHead;
    table[index].songHead = newNode;
}

void GenreHashTable::search(const string &genreName) const
{
    int index = hash1(genreName);
    int step = hash2(genreName);
    int i = 0;

    while (table[index].occupied)
    {
        if (!table[index].deleted && table[index].genreName == genreName)
        {
            SongNode *current = table[index].songHead;
            cout << "\nSongs in Genre: " << genreName << ":\n";
            while (current)
            {
                cout << "- " << current->songData.getTitle() << " by " << current->songData.getArtist() << endl;
                current = current->next;
            }
            return;
        }
        i++;
        index = (index + i * step) % tableSize;
    }
    cout << "\nGenre not found.\n";
}

void GenreHashTable::display() const
{
    cout << "\nCurrent HashTable (Genres):\n";
    cout << setw(30) << left << "Genre"
         << setw(30) << "Title"
         << setw(25) << "Artist"
         << "Popularity\n";
    cout << string(100, '*') << endl;

    bool foundGenres = false;

    for (int i = 0; i < tableSize; i++)
    {
        if (table[i].occupied && !table[i].deleted)
        {
            foundGenres = true;
            SongNode *current = table[i].songHead;

            // Print each song in genre
            while (current)
            {
                cout << setw(30) << left << table[i].genreName
                     << setw(30) << current->songData.getTitle()
                     << setw(25) << current->songData.getArtist()
                     << current->songData.getPopularity() << endl;
                current = current->next;
            }
        }
    }

    if (!foundGenres)
    {
        cout << "No genres in the hash table." << endl;
    }
}

// Remove function for GenreHashTable (affects main menu)
bool GenreHashTable::remove(const string &genreName, Song *&songDatabase, int &numSongs)
{
    int index = hash1(genreName);
    int step = hash2(genreName);
    int i = 0;

    while (table[index].occupied)
    {
        if (!table[index].deleted && table[index].genreName == genreName)
        {
            table[index].deleted = true;

            // Free memory for song nodes
            SongNode *current = table[index].songHead;
            while (current)
            {
                SongNode *next = current->next;
                delete current;
                current = next;
            }
            table[index].songHead = nullptr;

            // Also remove from main database
            removeSongsByGenre(songDatabase, numSongs, genreName);

            return true;
        }
        i++;
        index = (index + i * step) % tableSize;
    }

    cout << "Genre '" << genreName << "' not found.\n";
    return false;
}

// Function to add songs into HASH TABLE ONLY
void addSongToHashTables(ArtistHashTable &artistTable, GenreHashTable &genreTable, Song *&songDatabase, int &numSongs, RecentMusicQueue &recentSongs)

{
    string title, artist, genre;
    int popularity;

    cout << "Enter song title: ";
    getline(cin, title);
    cout << "Enter artist name: ";
    getline(cin, artist);
    cout << "Enter genre: ";
    getline(cin, genre);

    popularity = errorHandling("Enter popularity (1-100): ", 1, 100,"Invalid. Please enter a number between 1 and 100.");

    Song newSong(title, artist, genre, popularity);

    artistTable.insert(newSong);
    genreTable.insert(newSong);

    
    Song *newDatabase = new Song[numSongs + 1];
    for (int i = 0; i < numSongs; i++)
    {
        newDatabase[i] = songDatabase[i];
    }
    newDatabase[numSongs] = newSong;

    delete[] songDatabase;
    songDatabase = newDatabase;
    numSongs++;

   
    recentSongs.Enqueue(newSong);

    cout << "Song added to hash tables successfully!\n";
}

// Modified function to handle hash table menu with queue
void handleHashTableMenu(Song *&songDatabase, int &numSongs, ArtistHashTable &artistTable, GenreHashTable &genreTable, RecentMusicQueue &recentSongs)
{
    int choice = 0;
    do
    {
        cout << "\n---------------------- Hash Table Menu ----------------------\n";
        cout << "1. Search by Artist\n";
        cout << "2. Search by Genre\n";
        cout << "3. Display Artists\n";
        cout << "4. Display Genres\n";
        cout << "5. Remove Artist\n";
        cout << "6. Remove Genre\n";
        cout << "7. Add Song\n";
        cout << "8. Return to main menu\n";
        cout << "Enter your choice: ";

        choice = errorHandling("Enter your choice (1-8): ", 1, 8,"Invalid choice. Please enter a number between 1 and 8.");
// !learned ", 1, 8,"
        cin.ignore(1000, '\n');

        string searchTerm;

        switch (choice)
        {
        case 1: // Search by Artist
            cout << "Enter artist name to search (exact name): ";
            getline(cin, searchTerm);
            artistTable.search(searchTerm);
            break;

        case 2: // Search by Genre
            cout << "Enter genre name to search (exact genre): ";
            getline(cin, searchTerm);
            genreTable.search(searchTerm);
            break;

        case 3: // Display all Artists
            artistTable.display();
            break;

        case 4: // Display all Genres
            genreTable.display();
            break;

        case 5: // Remove Artist - updated 
            cout << "Enter artist name to remove (exact name): ";
            getline(cin, searchTerm);
            artistTable.remove(searchTerm, songDatabase, numSongs);
            break;

        case 6: // Remove Genre - updated 
            cout << "Enter genre name to remove (exact genre): ";
            getline(cin, searchTerm);
            genreTable.remove(searchTerm, songDatabase, numSongs);
            break;

        case 7: // Add Song to Hash Tables and main menu
            addSongToHashTablesAndDatabase(artistTable, genreTable, songDatabase, numSongs, recentSongs);
            break;

        case 8: // Return to main menu
            cout << "Now going back to main menu...\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8);
}

// Being able to add songs to both hash tables and the main database
void addHashMain(ArtistHashTable &artistTable, GenreHashTable &genreTable,
                                    Song *&songDatabase, int &numSongs, RecentMusicQueue &recentSongs)
{
    string title, artist, genre;
    int popularity;

    cout << "Enter song title: ";
    getline(cin, title);
    cout << "Enter artist name: ";
    getline(cin, artist);
    cout << "Enter genre: ";
    getline(cin, genre);

    popularity = errorHandling("Enter popularity (1-100): ", 1, 100,
                               "Invalid. Please enter a number between 1 and 100.");

    Song newSong(title, artist, genre, popularity);

    artistTable.insert(newSong);
    genreTable.insert(newSong);

   
    Song *newDatabase = new Song[numSongs + 1];
    for (int i = 0; i < numSongs; i++)
    {
        newDatabase[i] = songDatabase[i];
    }
    newDatabase[numSongs] = newSong;

    delete[] songDatabase;
    songDatabase = newDatabase;
    numSongs++;

    recentSongs.Enqueue(newSong);

    cout << "Song added to hash tables and main database successfully!\n";
}
