#include "manager.h"
#include <iostream>

// Constructor
PlaylistManager::PlaylistManager()
{
    head = nullptr;
    playlistCount = 0;
}

// Destructor
PlaylistManager::~PlaylistManager()
{
    PlaylistManagerNode *current = head;
    PlaylistManagerNode *next = nullptr;

    while (current)
    {
        next = current->next;
        delete current->playlist; // Delete playlist
        delete current;           // Delete node
        current = next;
    }
}

//*********************************
// Create new playlist
//*********************************
void PlaylistManager::createPlaylist(const string &name)
{
    Playlist *newPlaylist = new Playlist(name);
    PlaylistManagerNode *newNode = new PlaylistManagerNode(newPlaylist);

    newNode->next = head;
    head = newNode;
    playlistCount++;

    cout << "Created playlist \"" << name << "\"" << endl;
}

//*********************************
// Delete playlist
//*********************************
bool PlaylistManager::deletePlaylist(const string &name)
{
    PlaylistManagerNode *current = head;
    PlaylistManagerNode *prev = nullptr;

    while (current)
    {
        if (current->playlist->getName() == name)
        {
            if (prev)
            {
                prev->next = current->next;
            }
            else
            {
                head = current->next;
            }

            delete current->playlist;
            delete current;
            playlistCount--;

            cout << "Deleted playlist \"" << name << "\"" << endl;
            return true;
        }

        prev = current;
        current = current->next;
    }

    cout << "Playlist \"" << name << "\" not found!" << endl;
    return false;
}

//*********************************
// Display all playlists
//*********************************
void PlaylistManager::displayAllPlaylists() const
{
    if (!head)
    {
        cout << "No playlists available." << endl;
        return;
    }

    cout << "\nAvailable Playlists:\n";
    cout << "------------------\n";

    PlaylistManagerNode *current = head;
    int count = 1;

    while (current)
    {
        cout << count++ << ". " << current->playlist->getName() << endl;
        current = current->next;
    }
}

//*********************************
// Find a playlist by name
//*********************************
Playlist *PlaylistManager::findPlaylist(const string &name)
{
    PlaylistManagerNode *current = head;

    while (current)
    {
        if (current->playlist->getName() == name)
            return current->playlist;
        current = current->next;
    }

    return nullptr;
}

//*********************************
// Add song to playlist
//*********************************
void PlaylistManager::addSongToPlaylist(const string &playlistName, const Song &song)
{
    Playlist *playlist = findPlaylist(playlistName);

    if (playlist)
    {
        playlist->addSong(song);
    }
    else
    {
        cout << "Playlist \"" << playlistName << "\" not found!" << endl;
    }
}

//*********************************
// Remove song from playlist
//*********************************
void PlaylistManager::removeSongFromPlaylist(const string &playlistName, const string &songTitle)
{
    Playlist *playlist = findPlaylist(playlistName);

    if (playlist)
    {
        if (playlist->removeSong(songTitle))
            cout << "Removed \"" << songTitle << "\" from playlist \"" << playlistName << "\"" << endl;
        else
            cout << "Song \"" << songTitle << "\" not found in playlist \"" << playlistName << "\"" << endl;
    }
    else
    {
        cout << "Playlist \"" << playlistName << "\" not found!" << endl;
    }
}

//*********************************
// Display songs in a playlist
//*********************************
void PlaylistManager::displayPlaylistSongs(const string &playlistName) const
{
    PlaylistManagerNode *current = head;

    while (current)
    {
        if (current->playlist->getName() == playlistName)
        {
            current->playlist->displaySongs();
            return;
        }
        current = current->next;
    }

    cout << "Playlist \"" << playlistName << "\" not found!" << endl;
}

//*********************************
// Display playlist management menu
//*********************************
void PlaylistManager::displayPlaylistMenu(Song *songDatabase, int numSongs)
{
    int choice = 0;

    do
    {
        cout << "\n~~~~~~~~~~ Playlist Management ~~~~~~~~~~\n";
        cout << "1. Create a new playlist\n";
        cout << "2. View all playlists\n";
        cout << "3. Delete a playlist\n";
        cout << "4. Add song to playlist\n";
        cout << "5. Remove song from playlist\n";
        cout << "6. View songs in playlist\n";
        cout << "7. Return to main menu\n";
        cout << "Enter your choice: ";

        // To not have infinite loop
        if (!(cin >> choice))
        {
            cin.clear();
            // Discard the invalid input
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue; // Skip loop and prompt user again
        }

        // Clear newline character
        cin.ignore(1000, '\n');

        string playlistName, songTitle;
        Playlist *playlist = nullptr;

        switch (choice)
        {
        case 1: // Create playlist
            cout << "Enter playlist name: ";
            getline(cin, playlistName);
            createPlaylist(playlistName);
            break;

        case 2: // View playlists
            displayAllPlaylists();
            break;

        case 3: // Delete playlist
            displayAllPlaylists();
            cout << "Enter playlist name to delete: ";
            getline(cin, playlistName);
            deletePlaylist(playlistName);
            break;

        case 4: // Add song to playlist
            displayAllPlaylists();
            cout << "Enter playlist name: ";
            getline(cin, playlistName);

            // Display available songs
            Song::displaySongs(songDatabase, numSongs);
            cout << "Enter song number to add: ";
            int songIndex;

            if (!(cin >> songIndex))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input." << endl;
                break;
            }
            cin.ignore(1000, '\n');

            songIndex--;
            if (songIndex >= 0 && songIndex < numSongs)
            {
                addSongToPlaylist(playlistName, songDatabase[songIndex]);
            }
            else
            {
                cout << "Invalid song number." << endl;
            }
            break;

        case 5: // Remove song from playlist
            displayAllPlaylists();
            cout << "Enter playlist name: ";
            getline(cin, playlistName);

            playlist = findPlaylist(playlistName);
            if (playlist)
            {
                playlist->displaySongs();
                cout << "Enter song title to remove: ";
                getline(cin, songTitle);
                removeSongFromPlaylist(playlistName, songTitle);
            }
            else
            {
                cout << "Playlist not found." << endl;
            }
            break;

        case 6: // View songs in playlist
            displayAllPlaylists();
            cout << "Enter playlist name: ";
            getline(cin, playlistName);
            displayPlaylistSongs(playlistName);
            break;

        case 7: // Return main menu
            cout << "Returning to main menu..." << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 7);
}
