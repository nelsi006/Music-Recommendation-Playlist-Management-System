#ifndef MUSIC_QUEUE_H
#define MUSIC_QUEUE_H
#include "music_b.h"
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

class RecentMusicQueue
{
private:
    int frontIndex;     // index of front of queue
    int length;         // number of items in queue
    Song *array;        // dynamic array to store songs
    int allocationSize; // size of array
    int maxLength;      // max size of queue

    void Resize()
    {
        // Allocate new array and copy existing items
        int newSize = allocationSize * 2;
        if (maxLength >= 0 && newSize > maxLength)
        {
            newSize = maxLength;
        }
        Song *newArray = new Song[newSize];
        for (int i = 0; i < length; i++)
        {
            int itemIndex = (frontIndex + i) % allocationSize;
            newArray[i] = array[itemIndex];
        }
        // Delete old array, assign new array, and assign new allocation size
        delete[] array;
        array = newArray;
        allocationSize = newSize;
        // Reset frontIndex to 0
        frontIndex = 0;
    }

public:
    RecentMusicQueue(int maximumLength = 100)
    {
        allocationSize = (0 == maximumLength) ? 0 : 1;
        array = new Song[allocationSize];
        length = 0;
        frontIndex = 0;
        maxLength = maximumLength;
    }
    ~RecentMusicQueue()
    {
        delete[] array;
    }

    Song Dequeue()
    {
        // Get item to front
        Song toReturn = array[frontIndex];

        // Decrement length and advance frontIndex
        length--;
        frontIndex = (frontIndex + 1) % allocationSize;
        // Return the front item
        return toReturn;
    }

    bool Enqueue(const Song &item)
    {
        // If at max length, dequeue oldest song to make room
        if (length == maxLength)
        {
            Dequeue();
        }
        if (length == allocationSize)
        {
            Resize();
        }

        // Enqueue the item and return true
        int itemIndex = (frontIndex + length) % allocationSize;
        array[itemIndex] = item;
        length++;
        return true;
    }

    int GetLength() const
    {
        return length;
    }

    int GetMaxLength() const
    {
        return maxLength;
    }

    bool IsEmpty() const
    {
        return 0 == length;
    }

    Song Peek() const
    {
        return array[frontIndex];
    }

    // New method to remove a song by title
    bool RemoveSongByTitle(const string &title)
    {
        if (IsEmpty())
        {
            return false;
        }

        // Create a temporary array to hold songs we want to keep
        Song *tempArray = new Song[allocationSize];
        int tempLength = 0;

        // Copy all songs except the one with matching title
        for (int i = 0; i < length; i++)
        {
            int index = (frontIndex + i) % allocationSize;
            if (array[index].getTitle() != title)
            {
                tempArray[tempLength++] = array[index];
            }
        }

        // If we didn't remove any songs, return false
        if (tempLength == length)
        {
            delete[] tempArray;
            return false;
        }

        // Replace the old array with the new one
        delete[] array;
        array = tempArray;
        length = tempLength;
        frontIndex = 0;

        return true;
    }

    void DisplayQueue() const
    {
        if (IsEmpty())
        {
            cout << "No recently added songs.\n";
            return;
        }

        cout << "\nRecently added songs (newest to oldest):\n";
        cout << setw(30) << left << "Title"
             << setw(30) << "Artist"
             << setw(30) << "Genre"
             << "Popularity\n";
        cout << string(100, '*') << endl;

        // For newest to oldest display

        for (int i = length - 1; i >= 0; i--)
        {
            int index = (frontIndex + i) % allocationSize;
            cout << setw(30) << array[index].getTitle()
                 << setw(30) << array[index].getArtist()
                 << setw(30) << array[index].getGenre()
                 << array[index].getPopularity() << endl;
        }
    }
};

#endif
