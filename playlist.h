#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "music_b.h"
#include <string>
using namespace std;

// Node structure for doubly linked list of songs
struct PlaylistNode
{
    Song song;
    PlaylistNode *next;
    PlaylistNode *prev;

    // Constructor
    PlaylistNode(const Song &s) : song(s), next(nullptr), prev(nullptr) {}
};

class Playlist
{
private:
    PlaylistNode *head;
    PlaylistNode *tail;
    string name;
    int size;

public:
    // Constructor and destructor
    Playlist(const string &playlistName);
    ~Playlist();

    // Getters
    string getName() const { return name; }
    int getSize() const { return size; }

    bool isEmpty() const { return size == 0; }
    void clear();

    //! NEW Implementation
    // Add a song to the playlist
    void addSong(const Song &song);

    // Remove a song from the playlist by title
    bool removeSong(const string &title);

    // Display all songs in the playlist
    void displaySongs() const;

    // Check if a song is in playlist
    bool containsSong(const string &title) const;
};

#endif
