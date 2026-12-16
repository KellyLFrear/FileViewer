# FileViewer

FileViewer is a desktop application developed using C++ and the Qt framework that allows users to monitor and analyze log files in real time. Inspired by the traditional command-line `tail` utility, FileViewer provides an interactive graphical user interface with automatic file loading, regular expression highlighting, and text capturing capabilities.

The application incorporates four object-oriented design patterns to promote code maintainability, modularity, flexibility, and reusability.

## Features

- **File Selection:** Browse and open local log and text files.
- **Automatic File Loading:** Monitor a selected directory and automatically display its most recently modified file.
- **Real-Time Tailing:** Continuously display newly generated file content with the ability to pause and resume monitoring.
- **Auto-Scrolling:** Automatically scroll to the latest file updates with the option to disable this behavior.
- **Regular Expression Highlighting:** Create and remove regex rules to identify and highlight matching text.
- **Text Capturing:** Capture selected text in a separate pop-out window for further analysis without interrupting file monitoring.
- **Flexible User Interface:** Hide, display, or detach the regular expression panel to customize the workspace.

## Technologies Used

- C++
- Qt 6
- Qt Widgets
- Qt Designer
- Qt Style Sheets (QSS)
- CMake
- MinGW
- Git & GitHub

## Design Patterns

FileViewer incorporates creational, structural, and behavioral design patterns.

| Design Pattern | Category | Implementation |
|---|---|---|
| Singleton | Creational | Manages a single instance of the application's main window. |
| Decorator | Structural | Combines background color, foreground color, and bold text formatting for regex highlighting. |
| Command | Behavioral | Encapsulates and groups user interface refresh operations through individual and macro commands. |
| Static Factory Method | Creational | Separates the creation of the Highlighter object from the main window. |

## Installation and Setup

### Prerequisites

- C++ compiler
- Qt 6 with Qt Widgets
- CMake
- Compatible compiler toolchain, such as MinGW for Windows

### Clone the Repository

```bash
git clone https://github.com/KellyLFrear/FileViewer.git
cd FileViewer
```

### Build the Application

Ensure that CMake is configured with the appropriate Qt installation and compiler before building.

```bash
cmake -S . -B build
cmake --build build
```

### Run the Application

On Windows:

```powershell
.\build\FileViewer.exe
```

## Contributors

### Kelly Frear

- Front-end development
- Graphical user interface design using Qt Designer
- Custom application styling using QSS
- Singleton and Decorator design pattern implementation
- Project documentation and presentation

### Joey Zamiski

- Back-end development
- Core file monitoring and processing functionality
- Test log file generation
- Command and Static Factory Method design pattern implementation
- Project documentation and presentation

## Project Background

FileViewer was developed as a graduate-level collaborative project for CS 542: Object-Oriented Design Patterns & Analysis at California State University San Marcos during Fall 2026.

The project's primary objective was to explore how multiple software design patterns can coexist within a functional application while improving its underlying architecture and maintainability.
