// This program calls the music class constructor.
// Nelsi Valdovinos-Lemus
#ifndef MUSIC_B_H
#define MUSIC_B_H
#include <string>
using namespace std;


class ArtistHashTable;
class GenreHashTable;

// NEW
extern int errorHandling(const string &prompt, int minValue, int maxValue,
                         const string &errorMessage);

class Song // Manages everything about a song. Title, artist, genre, and popularity.
{
private:
    struct SongDetails
    { /// Struct to hold song details
        string title;
        string artist;
        string genre;
        int popularity;
    } details; // instance of struct can access with the dot notion

    string title, artist, genre;
    int popularity;

public:
    // Default constructor
    Song()
    {
        title = "";
        artist = "";
        genre = "";
        popularity = 0;
    }
    // Constructor with parameters
    Song(string, string, string, int);

    void setTitle(string);
    void setArtist(string);
    void setGenre(string);
    void setPopularity(int);

    string getTitle() const
    {
        return title;
    }
    // accessor
    string getArtist() const
    {
        return artist;
    }

    string getGenre() const
    {
        return genre;
    }

    int getPopularity() const
    {
        return popularity;
    }
    // For merge sort
    static void mergeSortSongs(Song *&songDatabase, int right, int left, string sortBy, bool ascending);
    static void merge(Song *songDatabase, int left, int right, int mid, string sortBy, bool ascending);
    static void sortSong(Song *songDatabase, int numSongs);

    // for remove song
    static void removeSong(Song *&songDatabase, int &numSongs);

    static void displaySongs(const Song *songDatabase, int numSongs);
    static void saveSongsToFile(const Song *songDatabase, int numSongs);
    static void loadSongsFromFile(Song *&songDatabase, int &numSongs);

    // for search song
    static void searchSong(Song *songDatabase, int numSongs);
    static void searchSong(Song *songDatabase, int numSongs, ArtistHashTable &artistTable, GenreHashTable &genreTable);
    static string lowerCase(const string &str);                              // Helper function
    static bool findCaseInsensitive(const string &str1, const string &str2); // Helper function
    static void sortForSearch(Song *songDatabase, int numSongs, string searchBy);
    static int binarySearch(Song *songDatabase, int numSongs, const string &searchTitle, string sortBy);
    // New, to display available genres
    static void displayAvailableGenres(const Song *songDatabase, int numSongs);
};

class UserProfile
{
private:
    string preferredGenre;

public:
    UserProfile(string); // constructor that will initialize users preferred genre

    void setPreferredGenre(string);

    string getPreferredGenre() const
    {
        return preferredGenre;
    }
    void updatePreferences(); // can have the user update their preferred genre
    void getRecommendations(const Song songDatabase[], int numSongs) const;
    // will find matching songs based on the users preferred genre

    //! NEW PROJECT D
    static void handleGetRecommendations(Song *songDatabase, int numSongs, UserProfile &user);
    static void updatePreferences(Song *&songDatabase, int &numSongs, UserProfile &user);
};

#endif
