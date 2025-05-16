Prior README Content
NO READ ME FOR A
PROJECT B-
Febuary 14, 2025 I added my Project A files which were :music_database.cpp,music.cpp,music.h, and songs.txt
Febuary 18, 2025 I added the merge sort algorithm, I choose merge sort because I understand it a bit more than quick sort and its fast. It is option 6 in the menu for now since I replaced it with the binary search I had last week. I will still implement a search algorithm which will take the place of option 7 in the menu. Though I just need to still figure out how to not make it so case sensitive like it originally was.
March 7, 2025 Finnally added search and sort functions that I've been working on for the past week. New File: I added these functions to a new file called "music_S&S.cpp". I did this because my other cpp file that has most of my functions was reaching 500 lines of code and I didnt like that so I created a new file. Im thinking Ill probably be doing that in the future a lot more? Just for code readabily and being able to track errors a lot better. Im thinking about doing the same thing when I add my linked lists and also future implementations for the following projects to come. Search: Time complexity is O(log n). I fixed the search function I had before which was binary search. I did linear seach as I explained in my standup video but then I switched back to binary search after you made me realize how less efficiant linear search is (time wise). In my search funcition I have quite a few helper functions such as lowerCase, findCaseInsensitive, sortForSearch, and binarySearch. lowerCase helps to convert a string to lowercase making search operations case insensitive, in this function is where I used your (tolower) suggestion. findCaseInsensitive checks if what the user inputs (str2) is a substring of anything matching in the playlist (str1) ingnoring case sensitivity. sortForSearch prepares data for binary search by sorting the music database using buble sort algorithm, it can sort by title, artist, genre, or popularity. binarySearch does a binary search on the sorted array thanks to "sortForSearch" and finds exact matches of what the user asks of. Sort: I used merge sort for my sorting algorithm. It's time complexity is O(n log n). I used two functions to make my sort happen, mergeSortSongs and merge. mergeSortSongs is the main recursive function that divides the array. merge is the functions that merges to two sortedsubarrays. The way it works is mergeSortSongs will divide the array into two halves and then call the merge function to combine the sorted halves.
March 11, 2025 Added more files to my project relating to my linked list. The linked list includes other playlists the user will add, delete, or view. I have a thought in mind that in the future I can have the Playlists that are in the linked list to have to user be able to add songs in them, though I dont know if its a good idea? What I havent implemented yet in the search for the linked list. The time complexity is O(n) for my playlistManager class which is a singly linked list, but I also have a struct called PlaylistNode which is a doubly linked list that I plan to probably use If I do stick with the plan that I mentioned. Which was adding songs in the Playlist singly liked list.

PROJECT C-
Added new file for queue implementation that includes enquque (O(1)), dequeue (O(1)),peek (O(1)), IsEmpty (O(1)),GetLength (O(1)) and a function called "DisplayQueue" (O(n)) which displays the songs from oldest to newest that the user has recently added. When the user adds a song using option 1 "Add a Song" it will get added in the users playlist and queue. Also the queue will manage the size of the queue to keep the most recently added songs in case it surpasses the maximum length of 100.
Fixed genre issue for search function. When user was to click they wanted to search for a genre it would only show the genre one time even if it was in the users playlist twice. To fix this once binary search is used and finds a match I added code that will additionally search again foward and backward for more matches. I've tested it and seems to work pretty well in fixing the issue.
Fixed infinite loop issue. Now whenever user input is needed there will be a default option if they enter something invalid or they will get the same prompt again. Fixed this because of my rubric on Project B.
(Project B rubric) Fixed linked list expansion, you had said "Expanding this feature to support separate song lists for each playlist would improve functionality" which I now implemented. I made it so that the user can add, remove, and view songs that are in the playlists the user has.
Thought I had an issue with my queue since I had the queue to be newest to oldest. When I added a song to the program it would be implemented to the top but the previous songs that are in the text files would not follow the format. The queue works I'm just still not sure how to properly form the songs from the text file to follow the same layout.
Added functionality for removal of a song to be removed from the queue aswell.
PROJECT D- 
4/17/25 Fixed genre search issue once more, I didnt save the file properly last time. Also was giving it some thought before but got more encouraged in the comment you left "Consider making the genre selection and display flow a bit smoother for future projects, though this is a minor note". I was thinking on making it a possiblity for the user to have control in what they wanted their favorite genre to be in the way of what was already available in the external file and if they ever wanted to add a genre that wasnt already available. This is exactly what I did though Im still working on making the genre that the user adds to show up in the list of available genres. 5/1/25 Found another error for Search option 7 When there are two Artists and you search for Artist only one of their songs will pop up (Same situation was happening with genre search). Same thing with Title, Binary search would only work to find one match but now with code added is searches foward and backward to find multiple matches.
4/29/25 Update In the last couple of days I have tested my program a bit and found and error in the music_database_b.cpp file in the int main area when displayAvailableGenres is called. If the user where to input a number bigger than 11 for a genre it would automatically have the users "Preferred genre" be coridos tumbados when in reality then wanted Alternative rock ect. What caused this error was that I made a switch statement that was only made for 10 options which was a big mistake. I now fixed it by getting rid of the switch statement.
5/1/25 Hash Tables I decided to take on double the work and create two hash tables. I did this because of the comment you made on the comment I had made in "Week 9 lab". To summarizing what I interpreted that you said was how if I only made the key to be artist and value to be genre wasnt great since artists can have multiple songs. So I made two hash tables 1 being the key of artist and value song I decided to go with songs instead of genres, though I have a linked list of all the songs. Therefore nothing gets overwritten and all the songs of the artist display. The second hash table is Key genre and values songs and artists. I decided to do this from the same comment you left in the lab "Would you be open to adding another hash table for genre-based searches?". I didnt think about doing this in the begining until you mentioned it, I like that I did this because it's a bit more broad. Since it tackles not just one but two things. Both hash functions use double hashing for decluttering, falling into the open addressing method. This method is best for large data which is what my project would be realistically. OPERATIONS Insert: This uses doble hashing, can store artist name in the hash table if it is not present already and can add the song to a linked lsit of songs for the artist. Time complexity-O(1)
Search: Finds artist or genre and will list all related songs. Time complexity-O(1).
remove: Will mark artist or genre bucket as deleted to free memory for song nodes. This only removes from hash table not the main menu playlsit. Time complexity-O(1).
display: Iterate through the whole table to print all artist/genres with related songs that are not deleted. Time complexity-O(1)
Everything that is related to the hash table are in the files "hash_table_d.h" and "hash_table_d.cpp". hash_table_d.h lists class definitions and function declrations, hash_table_d.cpp lists all the operations and menu intergration.
In "hash1" I computed and index using the character values that are multiplyed by 31 a prime number that I thought would work well with my type of data. Since it could help distribute hash values evenly and avoide a great amount of collisions.
In "hash2" the multiplyer is 17, using 31 would make both hashes store keys in similar if not the same location.


________________________________________
Project E
Student Info
-	Name: Nelsi Valdovinos
-	Repository: https://github.com/Reedley-College-CSCI/csci-41-sp25-project-e-data-retrieval-and-processing-nelsi-valdovinos-lemus.git

________________________________________
Project Summary
Brief overview of your application:

-	What does your program do? It prompts users to get song recommendations based on file I made with random songs, they can create playlists as well as being able to add songs in the playlists, they can remove and view both songs and playlists. You can sort your songs through title, genre or popularity. Search for a song and view recently added songs. My program is very similar to the music app Spotify which is where I got my inspiration from.   
-	What kind of data does it process? It has data structures such as hash tables, a queue, doubly linked lists, and dynamic arrays. 
-	What problem does it solve or what functionality does it provide? The problem it solves is that it can manage other playlists along with adding songs in them besides the user’s main playlist. Also helps to provide the user with recommendations on their preferred genre. Some of the functionalities my program has are having a hash table, queue, search and sort, and a doubly linked list. 
________________________________________
Requirements Checklist and Where They Are Met
Area	How Requirement Is Met	File/Class
Add/Remove	For both I used my hash table implementation which had to do with removing an artist and removing a genre. The original option I had for removal was to remove a song by its number which waws displayed on the left-hand side. I turned it into a sub-menu so when the user enters 5 they will then be directed to the sub menu with 4 options. Those options being to remove artist, genre, song number and to return to the main menu. The way the user can add a song is pretty simple they enter the title, genre, artist and popularity. That song then gets added to the external songs txt file I have. 	music_database_b.cpp
Data Structures	I have various structures in my program, one being RecentMusicQueue which is exactly what it is a queue based on recent songs the user has added. When introduced to stacks and queues this was my first thought since my project is inspired by Spotify. A queue is something very important to users. Since it is what shows the user what song will play next. In my case I can’t have the user play a song though I would love if I could, currently the user can only add, remove, and search for songs. I thought it would be best to have a queue on the most recent songs the user has added. I do have a fixed amount of memory if there were to ever be too many songs then the oldest songs would be removed to fit the more recently added songs. This also best supports FIFO. Along with it being efficient since enqueue dequeue, and peek have a O(1) time complexity. 	Music_queue.h
Input Validation	I recently created a function called “errorHandling” which does what you would expect it does, handle errors. Throughout the main menu and sub-menus, the function keeps the user in a loop until they enter a correct input. This helps to avoid infinite loops or having a runtime error. 	music_b.cpp, music_database_b.cpp
Security Checklist	See Security Checklist Section	This document
Ethics Checklist	See Ethics Checklist section	This document
Advanced Techniques	I used what I learned in CSCI-40 being how to read in and write out files. I practiced this in my two external txt files I have “songs_b.txt” and “recommended_songs.txt”.  I also used pointers a lot in this program for dynamic arrays, linked lists, and OOP for some of my classes. Some of the classes being Song, Playlist, and UserProfile.	Music_b.cpp, playlist.cpp, music_queue.h, music_database_b.cpp
Searching and Sorting	For sorting I did a merge sort, the user got to decide what they wanted to sort i.e. Title, genre, Artist or Popularity. After that they got to pick the order of the sort being ascending or descending. In searching I did a binary search though at first cracking case sensitivity was a bit difficult. Though your feedback in one of my checks in videos helped along with creating the functions lowerCase and findCaseInsensitive. Also, now I added the search options I had for my hash table to a sub menu for search. Those options are being able to search for artist/genre.	music_S&S.cpp, hash_table_d.cpp
Algorithm Complexity	Merge Sort O(n log n), Binary Search O(log n), Queue Enqueue, Dequeue, and peek O(1), Hash Table Insert, search and delete O(1), linked list Add and Remove O(n).	music_S&S.cpp, hash_table_d.cpp, music_queue.h, playlist.cpp
User Interface	The user interface is listed in a menu form. Numbered by 1-10 some of the options, such as two five and seven, lead to sub-menus which prompt the user with more options. I did this because I did not want the main menu to overwhelm the user with a vast number of options to choose from. I decided to create the three sub menus since those options had multiple other options that related to them. I also thought it was a more structured and organized approach. Also, I made sure to make my displays as readable as possible in creating barriers with the symbols -, ~, and * to differ from other options chosen before. 	Music_database_b.cpp, music_S&S.cpp, hash_table_d.cpp, playlist.cpp, music_b.cpp
Modularity	I pride myself in splitting up all my files and organizing them in not having a function in a file that it does not belong in. I also took note in what you mentioned to us last semester about how in your Fall 2024 class a student turned in 13 files, which you thought was good. This is why I am turning in 13 files. 	All files
Readability	I added comments throughout all of my files and kept the names of variables consistent. Though the file music_b.cpp is the longest being 751 lines of code I made it very readable by breaking it into sections and having eye catching comments. I did this to make sure you know what each function is, along with commenting at the top what functions the file holds.	All files
README	[This document; covers all Project E requirements]	README.md

________________________________________
Changes from Previous Projects and Code Reviews
-	From Project C:
-	I fixed the issue of multiple songs in one genre not showing up when the user wants to search for a genre. The same issue happened when searching for an artist. I also made my genre selection display flow better like how you had mentioned in the rubric. I ended up creating a menu with all the available genres in the main songDatabase being the txt file and if the user were to create a new genre from adding a song it would also be added to the available genres display. This makes everything a bit more connected and flow better.
-	From Project D:
-	I got feedback from you and Denise. Both mentioned how my program didn’t make sense for having the option 11 “Hash table” since the user would not know what that is. This is why I now have sub-menus for some of my main menu options that correlate to the hash table options I had before such as searching, deleting and displaying. I also implemented a new function called “error handling” which helps for user input validation.
-	From most recent code review:
-	The only real response I got from one of my peers was “It would also be cool to display albums or artists as recommendations. Really good work overall”. I did not take this into consideration since I was focused on refining other errors I had found and the feedback you had given me.
________________________________________
Data Structures Used
-	Primary, secondary: My primary structures were two Hash Tables, one for artist names and the other for genres, a Queue for recent added songs, a doubly linked list for the user to add songs into a Playlist which is a part of a Singly linked list. My Secondary data structure would be a Dynamic array for the main playlist of the user along with my merge sort algorithm.
-	Why Chosen: For starters I thought having two hash tables would be user friendly since it would give the user not one but two options to look for something. A queue worked better for my program since that is what Spotify has, and it made sense to have a queue for recently added songs since that is one of the functionalities my program provides for the user, being able to add a song. A doubly linked list allowed for more flexibility in the songs the user could add and remove to a song because of it being able to go forward and backward. A singly linked list worked best for adding playlists since it would only need to traverse forward. Lastly a dynamic array is efficient for my program since it expands due to how many songs a user can input. 

________________________________________
Algorithm Time Complexities (include major algorithms--you might have multiple searches, etc.)
Operation	Algorithm Used	Big-O Complexity	Notes
Search (Title)	Binary 	O(Log n)	Used sortForSearch function with binarySearch function in music_S&S.cpp
Search (Artist and Genre)	Hash Table	O(1)	Used double hashing and linked list for efficiency. 
Sort	Merge Sort	O(n log n)	Function mergeSortSongs in file music_S&S.cpp.
Queue	FIFO	O(1)	RecentMusicQueue in file music_queue.h adds and removes recent songs. 
Reading and Writing	fstream 	O(n)	Reading and writing text files.
			

________________________________________
 Ethics Checklist
Example Only:
The following is a sample for how much depth and organization is expected.
You must customize this section based on your own project's data, purpose, and audience.

-	Potential Harms to the Public:
If the user misunderstands what “preferred genre means” it can lead to their “recommendations” not being accurate. Also, I don’t have input validation for any inappropriate naming when it comes naming playlists. This can cause others to possibly find something offensive in a user’s playlist.
Prompt: What could go wrong if your data were wrong, misused, or misunderstood?

-	How Harms Were Addressed:
I have input validation in all the places I ask for user input. I list the options for the user to enter and what is expected to enter whether it is a string input or integer input. 
Prompt: What measures did you add to avoid harming users?

-	Positive Contribution to the Public:
My program helps users to find other songs besides the ones they have in their playlists already using the recommendations option. Along with being able to manipulate their songs and playlists through sort, search, add, and remove. They have a lot of control at their fingertips.
Prompt: How does your project make people's lives better or more informed?

-	Who Exactly Is the Public:
Anyone who listens to music but specifically students, and music lovers since I think those are the people who listen to music most.
Prompt: Who benefits most from your program?

________________________________________
Security Checklist
Example Only:
The following is a sample format and summary depth expected.
You must create a checklist that matches your own project's fields and risks.

Data	Sensitivity	Impact	Confidentiality	Integrity	Availability
User preferred genre	Low	Medium	Low	Medium	High
Song files	Low	High	Low	High	High
Playlists linked list	Low	High	Low	High	High
Hash table	Low	High	Low	High	High
Recommended songs file	Low	High	Low	High 	High

Security Considerations Summary:

-	All my Data
If any of my data were to be breached the user would not be in any danger. The only possible damage that could happen is the user to be embarrassed by their music taste.

Prompt: For each data type you collect, ask:

-	Could leaking this data hurt someone? No if any of the data I used in my program was leaked it would not hurt someone. Since the data is not intimate it is just the music taste of a person.
-	What steps protect the data's confidentiality, accuracy, and availability? Being able to read and write from my external files, if that isn’t one of the first things that work the program will not be functional and the user will not have the program be available to them. For confidentiality there is no danger since my data isn’t sensitive. Accuracy is very important, which is why I have my errorHandling function to prevent invalid entries.

________________________________________
How to Compile and Run
Have all 12 files open and run the program. Disregard "Valdovinos_Test.png" this is a picture of some of my tests I ran.

________________________________________
Known Issues or Future Enhancements
-	Would like to learn how to actually be able to play the songs in the users playlist. Also, I would like to be able to implement an option to be able to add the recommended songs to the user’s playlist.

________________________________________
Acknowledgments
-	In every Project I would always go back and reference the labs we would do along with sometimes looking at the slides. YouTube, TikTok and Instagram were big contributions to learning new things besides what I was learning in class already. I don’t remember most of the content creators I learned things from but I for sure know “CodeBeauty” and “Sajjaad Khader” on YouTube especially. Also to begin with I got my inspiration from Spotify. Along with getting feedback from you and my peers
