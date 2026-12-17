# My Dictionary Organizer | C++ DSA Project

A console-based Dictionary Management System developed in C++ using fundamental and advanced Data Structures and Algorithms (DSA). The application organizes words according to their Parts of Speech (POS) and supports multiple meanings, efficient word searching, deletion, bookmarks, recent-word history, and permanent file storage.

## 📌 Project Overview

My Dictionary Organizer is a data-structure-based application that provides an organized way to manage dictionary words and their meanings.

Words are categorized according to their Parts of Speech, such as nouns, verbs, adjectives, and adverbs. Each category maintains its own AVL Tree for storing and managing words, while linked lists are used to handle multiple meanings.

The project demonstrates the practical implementation of different data structures and their integration into a single application.

## ✨ Features

### 1. Word Management
- Insert a new word with its Part of Speech and meaning.
- Insert multiple words under the same Part of Speech.
- Add new Parts of Speech.
- Add multiple meanings to an existing word.
- Prevent duplicate word insertion within the same Part of Speech.

### 2. Search Operations
- Search for a word's meanings by specifying its Part of Speech.
- Find the Part of Speech associated with a word.
- Display all meanings of a searched word.

### 3. Display Dictionary
- Display the complete dictionary with all words and meanings.
- Display all words belonging to a specific Part of Speech.
- Display words without their meanings.
- Display all available Parts of Speech.
- Count the number of words under each Part of Speech.

### 4. Delete Operations
- Delete a specific word.
- Delete a particular meaning of a word.
- Delete all words belonging to a specific Part of Speech.
- Delete the entire dictionary.

### 5. Favourites / Bookmarks
- Add dictionary words to favourites.
- Remove words from favourites.
- Display favourite words along with their meanings.

### 6. Recent Word History
- Track recently inserted or searched words.
- Display the five most recent entries.
- Automatically overwrite the oldest entry when the queue becomes full.

### 7. File Handling and Data Persistence
- Load dictionary data automatically when the application starts.
- Save dictionary words and their meanings in `dictionary.txt`.
- Save favourite words and their meanings in `favourites.txt`.
- Choose whether to save changes or exit without saving.

## 🧠 Data Structures Used

This project demonstrates the implementation and integration of the following data structures:

| Data Structure | Application |
|---|---|
| AVL Tree | Stores words alphabetically under each Part of Speech and supports balancing during insertion. |
| Singly Linked List | Stores multiple meanings associated with a word. |
| Linked List | Maintains different Parts of Speech and their corresponding dictionary trees. |
| Stack | Tracks ancestor nodes during AVL insertion and supports favourite/bookmarked words. |
| Circular Queue | Maintains the five most recently inserted or searched words. |

### Data Organization

The dictionary follows a hierarchical organization:

```text
Dictionary
    |
    |-- Part of Speech (Linked List)
    |       |
    |       |-- Noun (AVL Tree)
    |       |       |
    |       |       |-- Apple
    |       |       |     |-- Meaning 1
    |       |       |     |-- Meaning 2
    |       |       |
    |       |       |-- Book
    |       |
    |       |-- Verb (AVL Tree)
    |       |
    |       |-- Adjective (AVL Tree)
    |
    |-- Other Parts of Speech
```

Each word node stores a linked list of its meanings.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Data Structures:** AVL Trees, Linked Lists, Stacks, Circular Queue
- **File Handling:** C++ File Streams (`ifstream`, `ofstream`)
- **Libraries:** 
  - `iostream`
  - `string`
  - `fstream`

## ⚙️ Installation and Setup

### Prerequisites

- A C++ compiler such as GCC (MinGW on Windows).
- A terminal or command prompt.
- Git (optional, for cloning the repository).

### 1. Clone the Repository

```bash
git clone https://github.com/wajeeha-batool2005/My-Dictionary
```

### 2. Navigate to the Project Directory

```bash
cd Dictionary-Organizer
```

*Use the actual directory name of your cloned repository if it differs.*

### 3. Compile the Program

Using GCC:

```bash
g++ -std=c++11 dictionary.cpp -o dictionary
```

### 4. Run the Program

**Windows:**

```bash
dictionary.exe
```

## 🎮 Application Menu

The program provides a menu-driven interface with the following main options:

```text
==============================================
==============================================
=                                            =
=           MY DICTIONARY ORGANIZER          =
=                                            =
==============================================
==============================================

---------------- MAIN MENU -----------------
1. Insert
2. Search
3. Display dictionary
4. Delete
5. View most recent searched or inserted words
6. Favourites / Bookmarks words
7. Exit program
--------------------------------------------
Enter choice:
```

Users can select an operation and follow the instructions displayed in the terminal.

## 💾 Data Storage

The application uses two separate text files:

**dictionary.txt**
- Stores Parts of Speech.
- Stores dictionary words.
- Stores all meanings associated with each word.

**favourites.txt**
- Stores bookmarked words.
- Stores their associated meanings.

When exiting, users can choose:

- **Save and Exit:** Saves dictionary and favourite data.
- **Don't Save and Exit:** Exits without saving the current session's changes.

## 🎯 Project Objectives

- Understand and implement fundamental and advanced data structures.
- Apply AVL Trees for organized word storage.
- Use linked lists to manage multiple meanings and classifications.
- Implement stack and queue operations in practical scenarios.
- Understand file handling and permanent data storage in C++.
- Integrate multiple data structures into a functional application.
