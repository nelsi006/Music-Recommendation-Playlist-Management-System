#include "playlist.h"
#include <iostream>
#include <iomanip>

// Constructor
Playlist::Playlist(const string &playlistName)
{
    name = playlistName;
    head = nullptr;
    tail = nullptr;
    size = 0;
}

// Destructor
Playlist::~Playlist()
{
    clear();
}

//*********************************
// Clear the playlist
//*********************************
void Playlist::clear()
{
    PlaylistNode *current = head;
    PlaylistNode *next = nullptr;

    while (current)
    {
        next = current->next;
        delete current;
        current = next;
    }

    head = nullptr;
    tail = nullptr;
    size = 0;
}

//! NEW

// Add a song to the end of the playlist
void Playlist::addSong(const Song &song)
{
    PlaylistNode *newNode = new PlaylistNode(song);

    if (isEmpty())
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }

    size++;
    cout << "Added \"" << song.getTitle() << "\" to playlist \"" << name << "\"" << endl;
}

// Remove a song from the playlist by title
bool Playlist::removeSong(const string &title)
{
    if (isEmpty())
        return false;

    PlaylistNode *current = head;

    while (current)
    {
        if (current->song.getTitle() == title)
        {
            // For removing node
            if (current == head && current == tail)
            {
                head = nullptr;
                tail = nullptr;
            }
            else if (current == head)
            {
                head = head->next;
                head->prev = nullptr;
            }
            else if (current == tail)
            {
                tail = tail->prev;
                tail->next = nullptr;
            }
            else
            {
                current->prev->next = current->next;
                current->next->prev = current->prev;
            }

            delete current;
            size--;
            return true;
        }
        current = current->next;
    }

    return false;
}

// Display all songs in the playlist
void Playlist::displaySongs() const
{
    if (isEmpty())
    {
        cout << "Playlist \"" << name << "\" is empty." << endl;
        return;
    }

    cout << "\nSongs in playlist \"" << name << "\":" << endl;
    cout << setw(5) << left << "#"
         << setw(30) << "Title"
         << setw(25) << "Artist"
         << setw(35) << "Genre"
         << "Popularity\n";
    cout << string(100, '*') << endl;

    PlaylistNode *current = head;
    int count = 1;

    while (current)
    {
        cout << setw(5) << left << count++
             << setw(30) << left << current->song.getTitle()
             << setw(25) << current->song.getArtist()
             << setw(35) << current->song.getGenre()
             << current->song.getPopularity() << endl;
        current = current->next;
    }
}

// Check if a song exists in the playlist
bool Playlist::containsSong(const string &title) const
{
    PlaylistNode *current = head;

    while (current)
    {
        if (current->song.getTitle() == title)
            return true;
        current = current->next;
    }

    return false;
}
