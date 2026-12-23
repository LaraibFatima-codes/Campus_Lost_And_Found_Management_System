# Campus Lost & Found Management System

A console-based **Campus Lost & Found Management System** developed using C++ to organize and manage records of lost and found items within a university campus.

## 📌 Project Overview

Losing personal belongings on a university campus can be frustrating, especially when there is no centralized system to report and track missing items.

The Campus Lost & Found Management System aims to make this process more organized by providing a simple platform to register lost and found items, view records, search for specific items, and track their recovery status.

This project was developed as an individual academic project for the **Programming Fundamentals** course to apply fundamental programming concepts to a practical, real-world problem.

## 🎯 Project Objectives

- Provide an organized way to record lost and found items.
- Maintain item information in a structured format.
- Make searching and tracking item records easier.
- Implement file handling for data storage and retrieval.
- Apply fundamental C++ programming concepts to a practical application.

## ✨ Features and Functionalities

The system includes the following features:

- **Register Lost Items:** Record details of items reported as lost.
- **Register Found Items:** Add details of items that have been found.
- **View All Records:** Display available lost and found item records.
- **Search Items:** Search records using relevant item information.
- **Check Item Status:** Check the status of an item using its unique report ID.
- **Update Recovery Status:** Mark an item as recovered.
- **Data Persistence:** Save and retrieve records using file handling.
- **Clear All Records:** Reset stored records when required.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Compiler:** GCC / G++
- **Development Environment:** Any C++ compatible IDE or code editor
- **Data Storage:** Text file (`campus_items.txt`)

## 💻 C++ Concepts Implemented

This project demonstrates the practical application of fundamental C++ concepts.

| Concept | Application |
|---|---|
| Structures (`struct`) | Organizing item information |
| Arrays | Storing multiple item records |
| Functions | Dividing the program into manageable tasks |
| Loops | Repeating menu operations |
| Conditional Statements | Handling decisions and validation |
| Switch Statements | Managing menu selections |
| Strings | Handling item details and descriptions |
| File Handling | Saving and retrieving records |

## ⚙️ How the System Works

1. The user launches the program.
2. The main menu displays the available operations.
3. The user selects an operation.
4. The system accepts or displays the relevant item information.
5. Records are stored in a text file for future access.
6. Users can search for records and check their recovery status.
7. The program continues until the user chooses to exit.

## 🚀 Getting Started

### Prerequisites

- A C++ compiler (GCC/G++).
- A code editor or IDE that supports C++.

### Installation and Execution

**Step 1: Clone the repository**

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
```

**Step 2: Open the project directory**

```bash
cd campus-lost-and-found-management-system
```

**Step 3: Compile the program**

```bash
g++ main.cpp -o lost_found
```

**Step 4: Run the program**

For Windows:

```bash
lost_found.exe
```

For Linux/macOS:

```bash
./lost_found
```

The program uses `campus_items.txt` to store item records in the program's working directory.

## 📁 Project Structure

```text
Campus-Lost-And-Found-Management-System/
│
├── main.cpp
├── README.md
│
├── Documentation/
│   └── Project_Documentation.pdf
│
├── Presentation/
│   └── Project_Presentation.pdf
│
└── Screenshots/
    └── Program_Output.png
```

## 📚 Project Resources

- **Source Code:** Available in this repository.
- **Project Documentation:** Available in the Documentation folder.
- **Project Presentation:** Available in the Presentation folder.
- **Video Overview:** [Insert your video link here]

## 👩‍💻 Project Developer

**Laraib Fatima**

Developed as an individual academic project for the Programming Fundamentals course.

## 🎓 Learning Outcomes

Through this project, I gained practical experience in:

- Applying fundamental C++ programming concepts.
- Organizing information using structures and arrays.
- Developing a menu-driven application.
- Working with file handling and data persistence.
- Understanding how programming can address everyday campus problems.
- Translating a project idea into a structured software solution.

## 🔮 Future Improvements

Possible enhancements for future versions include:

- A graphical user interface (GUI).
- User authentication and access control.
- Advanced search and filtering options.
- Database integration.
- A more comprehensive item recovery and notification system.

---

**Developed as part of the Programming Fundamentals course.**

*Learning through building, one project at a time.*
