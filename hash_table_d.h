// Hash Table Header File  HASH_TABLE_D_H

#ifndef HASH_TABLE_D_H
#define HASH_TABLE_D_H

#include <iostream>
#include <string>
#include "music_b.h"
#include "music_queue.h" // For RecentMusicQueue

using namespace std;

// Node for storing songs in the hash table
struct SongNode
{
    Song songData;
    SongNode *next;

    SongNode(const Song &song) : songData(song), next(nullptr) {}
};

// Base class for hash tables
class HashTableBase
{
protected:
    static const int tableSize = 101;

public:
    HashTableBase() {}
};

// Artist Hash Table
class ArtistHashTable : public HashTableBase
{
protected:
    struct ArtistBucket
    {
        string artistName; // Key
        bool occupied;
        bool deleted;
        SongNode *songHead; // Value (song) in linked list of songs

        ArtistBucket() : occupied(false), deleted(false), songHead(nullptr) {}
    };

    ArtistBucket table[tableSize];

    // Declare hash functions in the derived class
    int hash1(const string &key) const;
    int hash2(const string &key) const;

public:
    ArtistHashTable();
    ~ArtistHashTable();

    void insert(const Song &song);
    void search(const string &artistName) const;
    // To affect main database
    bool remove(const string &artistName, Song *&songDatabase, int &numSongs);
    void display() const;
};

// Genre Hash Table
class GenreHashTable : public HashTableBase
{
protected:
    struct GenreBucket
    {
        string genreName; // Key
        bool occupied;
        bool deleted;
        SongNode *songHead; // Value (songs) in linked list

        GenreBucket() : occupied(false), deleted(false), songHead(nullptr) {}
    };

    GenreBucket table[tableSize];

    // Declare hash functions in the derived class
    int hash1(const string &key) const;
    int hash2(const string &key) const;

public:
    GenreHashTable();
    ~GenreHashTable();

    void insert(const Song &song);
    void search(const string &genreName) const;
    // To affect main database
    bool remove(const string &genreName, Song *&songDatabase, int &numSongs);
    void display() const;
};

// Function to remove songs by artist from the main database
void removeSongsByArtist(Song *&songDatabase, int &numSongs, const string &artistName);

// New function to remove songs by genre from the main database
void removeSongsByGenre(Song *&songDatabase, int &numSongs, const string &genreName);

void handleHashTableMenu(Song *&songDatabase, int &numSongs, ArtistHashTable &artistTable, GenreHashTable &genreTable, RecentMusicQueue &recentSongs);

void addHashMain(ArtistHashTable &artistTable, GenreHashTable &genreTable,
                                    Song *&songDatabase, int &numSongs, RecentMusicQueue &recentSongs);

#endif
