#ifndef MANAGER_H
#define MANAGER_H

#include "playlist.h"

// Node for linked list of playlists
struct PlaylistManagerNode
{
    Playlist *playlist;
    PlaylistManagerNode *next;

    PlaylistManagerNode(Playlist *p) : playlist(p), next(nullptr) {}
};

class PlaylistManager
{
private:
    PlaylistManagerNode *head;
    int playlistCount;

public:
    // Constructor and destructor
    PlaylistManager();
    ~PlaylistManager();

    // Options
    void createPlaylist(const string &name);
    bool deletePlaylist(const string &name);
    void displayAllPlaylists() const;

    // Display Playlist Manager menu
    void displayPlaylistMenu(Song *songDatabase, int numSongs);

    // NEW
    Playlist *findPlaylist(const string &name);
    void addSongToPlaylist(const string &playlistName, const Song &song);
    void removeSongFromPlaylist(const string &playlistName, const string &songTitle);
    void displayPlaylistSongs(const string &playlistName) const;
};

#endif
