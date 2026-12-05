# ReGit

A lightweight and simple Windows desktop application written in C++ that lets you run the most common Git commands without opening the terminal.

## Features

* **Clone Repository:** Paste a GitHub URL and download any repository with a single click.
* **Quick Git Actions:** Dedicated buttons for `git status`, `git pull`, and `git add .`.
* **Commit & Push:** Type your commit message directly into the text box and push your changes to GitHub.
* **Live Output:** View real-time Git feedback clearly inside the built-in output window.

## Requirements

* **Operating System:** Windows 10 or 11
* **Git:** [Git for Windows](https://git-scm.com) must be installed on your system.

## Usage

1. Download `ReGit.exe` (or build it from source).
2. Place `ReGit.exe` inside your project folder (or launch it anywhere to clone a new repository).
3. Paste a repository URL or click the buttons to execute your Git commands.

## Building from Source

If you have a C++ compiler such as MinGW (`g++`) installed, you can compile the `.exe` yourself using the following command:

```bash
g++ main.cpp -o ReGit.exe -mwindows
```

*(The `-mwindows` flag ensures the app launches as a native Windows GUI without a console window in the background.)*

## License

This project is open-source and free to use.
