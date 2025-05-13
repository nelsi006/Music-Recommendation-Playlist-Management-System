// Implementation of sort and search functions
// Nelsi Valdovinos-Lemus
#include "music_b.h"
#include "hash_table_d.h"  
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
// Functions in this file:
// - Song::sortSong
// - Song::mergeSortSongs
// - Song::merge
// - Song::lowerCase
// - Song::findCaseInsensitive
// - Song::sortForSearch
// - Song::binarySearch
// - Song::searchSong

string Song::lowerCase(const string &str)
{
    string lowerStr = str;
    for (size_t i = 0; i < lowerStr.length(); i++)
    {
        lowerStr[i] = tolower(lowerStr[i]); // Convert to lowercase
    }
    return lowerStr;
}

// Helper function to find substring in a string
bool Song::findCaseInsensitive(const string &str1, const string &str2)
{
    string lowerStr1 = lowerCase(str1);
    string lowerStr2 = lowerCase(str2);

    size_t position = lowerStr1.find(lowerStr2);
    if (position != string::npos)
    {
        // string::npos is returned when substring not found
        // If position not equal "string::npos" then substring was found
        return true;
    }
    else
    {
        // If position equals string::npos substring was not found
        return false;
    }
}
// Menu for user to select how to sort music database
void Song::sortSong(Song *songDatabase, int numSongs)
{
    cout << "\nSort songs by:\n";
    cout << "1. Title\n";
    cout << "2. Artist\n";
    cout << "3. Genre\n";
    cout << "4. Popularity\n";

    int sortChoice;
    cout << "Enter your choice (1-4): ";

    // For an infinite loop
    if (!(cin >> sortChoice))
    {
        // Clear the error state
        cin.clear();
        // Discard invalid input
        cin.ignore(1000, '\n');
        cout << "Invalid input. Using default sort by title.\n";
        sortChoice = 1; // Default to title
    }
    else
    {
        // Clear newline character
        cin.ignore(1000, '\n');
    }

    cout << "\nSort order:\n";
    cout << "1. Ascending\n";
    cout << "2. Descending\n";
    int orderChoice;
    cout << "Enter your choice (1-2): ";

    // For infinite loop
    if (!(cin >> orderChoice))
    {
        cin.clear();
        // Discard the invalid input
        cin.ignore(1000, '\n');
        cout << "Invalid input. Using default ascending order.\n";
        orderChoice = 1; // Default to ascending
    }
    else
    {
        // Clear newline character
        cin.ignore(1000, '\n');
    }

    string sortBy;
    switch (sortChoice)
    {
    case 1:
        sortBy = "title";
        break;
    case 2:
        sortBy = "artist";
        break;
    case 3:
        sortBy = "genre";
        break;
    case 4:
        sortBy = "popularity";
        break;
    default:
        sortBy = "title";
    }

    bool ascending;
    if (orderChoice == 1)
    {
        ascending = true;
    }
    else
    {
        ascending = false;
    }
    mergeSortSongs(songDatabase, 0, numSongs - 1, sortBy, ascending);
    cout << "\nSongs sorted successfully!\n";
}
// Merge sort function to sort songs
void Song::mergeSortSongs(Song *&songs, int left, int right, string sortBy, bool ascending)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSortSongs(songs, left, mid, sortBy, ascending);
        mergeSortSongs(songs, mid + 1, right, sortBy, ascending);
        merge(songs, left, mid, right, sortBy, ascending);
    }
}

// Merge function to merge sorted subarrays
void Song::merge(Song *songs, int left, int mid, int right, string sortBy, bool ascending)
{
    int mergedSize = right - left + 1;
    Song *mergedSongs = new Song[mergedSize];
    int mergePos = 0;
    int leftPos = left;
    int rightPos = mid + 1;

    while (leftPos <= mid && rightPos <= right)
    {
        bool compareResult;
        if (sortBy == "title")
        {
            //"?" means if ascending is true then compareResult will get the value of <= else >=
            compareResult = ascending ? (songs[leftPos].getTitle() <= songs[rightPos].getTitle()) : (songs[leftPos].getTitle() >= songs[rightPos].getTitle());
        }
        else if (sortBy == "artist")
        {
            compareResult = ascending ? (songs[leftPos].getArtist() <= songs[rightPos].getArtist()) : (songs[leftPos].getArtist() >= songs[rightPos].getArtist());
        }
        else if (sortBy == "genre")
        {
            compareResult = ascending ? (songs[leftPos].getGenre() <= songs[rightPos].getGenre()) : (songs[leftPos].getGenre() >= songs[rightPos].getGenre());
        }
        else
        {
            compareResult = ascending ? (songs[leftPos].getPopularity() <= songs[rightPos].getPopularity()) : (songs[leftPos].getPopularity() >= songs[rightPos].getPopularity());
        }

        // Compare songs based on the selected sorting criteria
        if (compareResult)
        {
            mergedSongs[mergePos++] = songs[leftPos++];
        }
        else
        {
            mergedSongs[mergePos++] = songs[rightPos++];
        }
    }
    // Copy remaining elements from the left subarray
    while (leftPos <= mid)
    {
        mergedSongs[mergePos++] = songs[leftPos++];
    }
    // Copy remaining elements from the right subarray
    while (rightPos <= right)
    {
        mergedSongs[mergePos++] = songs[rightPos++];
    }
    // Copy merged songs back to the original array
    for (int i = 0; i < mergedSize; i++)
    {
        songs[left + i] = mergedSongs[i];
    }

    delete[] mergedSongs;
}

// Bubble sort function to sort songs for search

void Song::sortForSearch(Song *songDatabase, int numSongs, string searchBy)
{
    // Outer loop goes through array, make sure largest element
    //  gets put in correct position
    for (int i = 0; i < numSongs - 1; i++)
    {
        // Inner loop goes through array, comparing elements that are next to each other
        // and swapping if in wrong order
        for (int j = 0; j < numSongs - i - 1; j++)
        {
            // Swap if the element found is greater than the next
            bool shouldSwap = false;
            // Check if the searchBy is title, artist, genre or popularity
            if (searchBy == "title")
            {
                // Convert to lowercase for case-insensitive comparison
                shouldSwap = lowerCase(songDatabase[j].getTitle()) >
                             lowerCase(songDatabase[j + 1].getTitle());
            }
            else if (searchBy == "artist")
            {
                shouldSwap = lowerCase(songDatabase[j].getArtist()) >
                             lowerCase(songDatabase[j + 1].getArtist());
            }
            else if (searchBy == "genre")
            {
                shouldSwap = lowerCase(songDatabase[j].getGenre()) >
                             lowerCase(songDatabase[j + 1].getGenre());
            }
            else if (searchBy == "popularity")
            {
                shouldSwap = songDatabase[j].getPopularity() >
                             songDatabase[j + 1].getPopularity();
            }
            // Swap if element found is greater than the next
            if (shouldSwap)
            {
                Song temp = songDatabase[j];
                songDatabase[j] = songDatabase[j + 1];
                songDatabase[j + 1] = temp;
            }
        }
    }
}

// Function for binary search on sorted songs

int Song::binarySearch(Song *songDatabase, int numSongs, const string &searchTitle, string sortBy)
{
    int left = 0;
    int right = numSongs - 1;

    // lowercase version of search criteria
    string searchLower = lowerCase(searchTitle);

    while (left <= right)
    {

        int mid = left + (right - left) / 2;

        string currentValue;

        if (sortBy == "title")
        {
            currentValue = lowerCase(songDatabase[mid].getTitle());
        }
        else if (sortBy == "artist")
        {
            currentValue = lowerCase(songDatabase[mid].getArtist());
        }
        else if (sortBy == "genre")
        {
            currentValue = lowerCase(songDatabase[mid].getGenre());
        }

        // Breaking down array to search
        if (currentValue == searchLower)
            return mid;

        else if (currentValue < searchLower)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

// Function to search and display a song by title, artist, genre, or popularity
void Song::searchSong(Song *songDatabase, int numSongs, ArtistHashTable &artistTable, GenreHashTable &genreTable)
{
    if (numSongs == 0)
    {
        cout << "No songs in the database to search.\n";
        return;
    }

    int searchChoice = 0;
    
    do {
        cout << "\n----- Search Songs Menu -----\n";
        cout << "1. Search by Title\n";
        cout << "2. Search by Artist (Hash Table)\n";
        cout << "3. Search by Genre (Hash Table)\n";
        cout << "4. Search by Popularity (minimum rating)\n";
        cout << "5. Return to Main Menu\n";
        cout << "Enter your choice: ";

        // For infinite loop
        if (!(cin >> searchChoice))
        {
            cin.clear();
            // Discard the invalid input
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please try again.\n";
            continue;
        }
        else
        {
            cin.ignore(1000, '\n'); // Clear the newline character
        }

        string searchTerms;
        int minPopularity = 0;
        string searchBy;

        switch (searchChoice)
        {
        case 1: // Title search 
            cout << "Enter exact search term: ";
            getline(cin, searchTerms);
            searchBy = "title";
            sortForSearch(songDatabase, numSongs, searchBy);
            
            // Display search results
            cout << "\nSearch Results:\n";
            cout << setw(5) << left << "#"
                 << setw(30) << "Title"
                 << setw(25) << "Artist"
                 << setw(35) << "Genre"
                 << "Popularity\n";
            cout << string(110, '~') << endl;

            {
                bool foundResults = false;
                int resultCount = 0;
                
                // First find one match using binary search
                int result = binarySearch(songDatabase, numSongs, searchTerms, searchBy);

                if (result != -1)
                {
                    foundResults = true;

                    // Display the found match
                    resultCount++;
                    cout << setw(5) << left << resultCount
                         << setw(30) << left << songDatabase[result].getTitle()
                         << setw(25) << songDatabase[result].getArtist()
                         << setw(35) << songDatabase[result].getGenre()
                         << songDatabase[result].getPopularity() << endl;

                    // Check for more matches by going backward
                    int leftIndex = result - 1;
                    string searchLower = lowerCase(searchTerms);

                    while (leftIndex >= 0)
                    {
                        string currentValue;
                        if (searchBy == "title")
                            currentValue = lowerCase(songDatabase[leftIndex].getTitle());

                        if (currentValue == searchLower)
                        {
                            resultCount++;
                            cout << setw(5) << left << resultCount
                                << setw(30) << left << songDatabase[leftIndex].getTitle()
                                << setw(25) << songDatabase[leftIndex].getArtist()
                                << setw(35) << songDatabase[leftIndex].getGenre()
                                << songDatabase[leftIndex].getPopularity() << endl;
                            leftIndex--;
                        }
                        else
                            break;
                    }

                    // Check for more matches by going forward
                    int rightIndex = result + 1;
                    while (rightIndex < numSongs)
                    {
                        string currentValue;
                        if (searchBy == "title")
                            currentValue = lowerCase(songDatabase[rightIndex].getTitle());

                        if (currentValue == searchLower)
                        {
                            resultCount++;
                            cout << setw(5) << left << resultCount
                                << setw(30) << left << songDatabase[rightIndex].getTitle()
                                << setw(25) << songDatabase[rightIndex].getArtist()
                                << setw(35) << songDatabase[rightIndex].getGenre()
                                << songDatabase[rightIndex].getPopularity() << endl;
                            rightIndex++;
                        }
                        else
                            break;
                    }
                }

                if (!foundResults)
                {
                    cout << "No matching songs found.\n";
                }
                else
                {
                    cout << "\nFound " << resultCount << " matching songs.\n";
                }
            }
            break;

        case 2: // Artist search (hash table)
            cout << "Enter artist name to search (exact name): ";
            getline(cin, searchTerms);
            artistTable.search(searchTerms);
            break;

        case 3: // Genre search (hash table)
            cout << "Enter genre name to search (exact genre): ";
            getline(cin, searchTerms);
            genreTable.search(searchTerms);
            break;

        case 4: // Popularity search 
            cout << "Enter minimum popularity rating (0-100): ";

            // For Infinite Loop
            if (!(cin >> minPopularity))
            {
                cin.clear();
                // Discard Invalid input
                cin.ignore(1000, '\n');
                cout << "Invalid input. Using default minimum of 0.\n";
                minPopularity = 0; // Default will be 0
            }
            else
            {
                cin.ignore(1000, '\n');
                // Clear the newline character
            }

            cout << "\nSearch Results:\n";
            cout << setw(5) << left << "#"
                 << setw(30) << "Title"
                 << setw(25) << "Artist"
                 << setw(35) << "Genre"
                 << "Popularity\n";
            cout << string(110, '~') << endl;

            {
                bool foundResults = false;
                int resultCount = 0;

                for (int i = 0; i < numSongs; i++)
                {
                    if (songDatabase[i].getPopularity() >= minPopularity)
                    {
                        resultCount++;
                        cout << setw(5) << left << resultCount
                             << setw(30) << left << songDatabase[i].getTitle()
                             << setw(25) << songDatabase[i].getArtist()
                             << setw(35) << songDatabase[i].getGenre()
                             << songDatabase[i].getPopularity() << endl;
                        foundResults = true;
                    }
                }

                if (!foundResults)
                {
                    cout << "No matching songs found.\n";
                }
                else
                {
                    cout << "\nFound " << resultCount << " matching songs.\n";
                }
            }
            break;

        case 5: // Return to main menu
            cout << "Returning to main menu...\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
            break;
        }
        
    } while (searchChoice != 5);
}
