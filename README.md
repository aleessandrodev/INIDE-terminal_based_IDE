<div align="center">

# INIDE

[![Language](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=c%2B%2B&logoColor=white)](#)
[![Version](https://img.shields.io/badge/version-v0.0.8a-blue)](#)
[![Platform](https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white)](#)
[![Platform](https://img.shields.io/badge/platform-Linux-0078D6?logo=linux&logoColor=white)](#)
[![Status](https://img.shields.io/badge/status-in%20development-orange)](#)
[![License](https://img.shields.io/badge/license-MIT-green)](#)

🇬🇧 English · 🇮🇹 [Italiano](https://github.com/aleessandrodev/INIDE-terminal_based_IDE/blob/v0.0.8a/README.it.md)

</div>

<img width="1919" height="1079" alt="image" src="https://github.com/user-attachments/assets/aaf73183-f740-4e63-af15-edbdedd55363" />

---

## 📖 Table of Contents

- [Description](#-description)
- [What's new in v0.0.8a](#-whats-new-in-v008a)
- [Known issues](#%EF%B8%8F-known-issues)
- [The two pages](#-the-two-pages)
- [Commands](#-commands)
- [Supported languages](#-supported-languages)
- [Project structure](#-project-structure)
- [Requirements](#-requirements)
- [Build](#-build)
- [Roadmap](#-roadmap)
- [Contributing](#-contributing)
- [License](#-license)
- [Author](#-author)

---

## 📝 Description

**INIDE** is a command-line IDE written in **C++**. It runs entirely in the terminal, has a **VIM**-inspired editor, and lets you write, compile and run code without leaving the program.

> The project is under active development (`v0.0.8a`): some features may change.

---

## ✨ What's new in v0.0.8a

- Fixed a bug that prevented running a `.py` or `.java` program on devices running Linux.
- Fixed a bug that prevented error lines from being displayed in the IDE after running `acr` or `cr`.
- Added storage of the input and output messages sent to the console, so previously entered commands and received output can be viewed on the **Functions** page.

---

## ⚠️ Known issues

- If you type on the last line of a file and the file length is **9**, **99**, **999**, **9999**, etc., the cursor will appear in the wrong position. It shows up one character before where it should be, so characters seem to appear in unexpected places. To work around it, add a line to the file by pressing `enter`.

> **ALL KNOWN ISSUES WILL BE FIXED IN FUTURE VERSIONS**

---

## 📑 The two pages

INIDE is organized into two pages:

| Page          | Description                                                                                                                                                                         |
| ------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Functions** | List and execution of commands (save, compile, create file, etc.) with a built-in console: create folders, navigate, create or delete files using system commands                    |
| **Editor**    | Edit the open file                                                                                                                                                                  |

---

## ⌨️ Commands

Commands are typed from the **Functions** page.

| Command | Action                           |
| ------- | -------------------------------- |
| `q`     | Quit the program                 |
| `s`     | Save the file                    |
| `b`     | Go back                          |
| `c`     | Compile (C++ only)               |
| `r`     | Run the file                     |
| `cr`    | Compile and run (C++ only)       |
| `ac`    | Auto compile (C++ only)          |
| `acr`   | Auto compile and run (C++ only)  |
| `sfe`   | Search for a file by extension   |
| `sfn`   | Search for a file by name        |
| `el`    | Error level                      |
| `cf`    | Create a file                    |
| `of`    | Open a file                      |

> 💡 `c` and `cr` only work for **C++**. `r` works for every language that can be opened with a double click (e.g. `py`, `html`).

---

## 🌐 Supported languages

Extensions recognized by the editor:

| Extension       | Language   |
| --------------- | ---------- |
| `.cpp`          | C++        |
| `.py`           | Python     |
| `.java`         | Java       |
| `.js`           | JavaScript |
| `.html`, `.htm` | HTML       |
| `.css`          | CSS        |
| `.json`         | JSON       |

---

## 🗂️ Project structure

```
INIDE/
├── main.cpp                      # Entry point
├── global.h/.cpp                 # Global variables and settings
├── codeLine.h/.cpp               # Code line management
├── cursor.h/.cpp                 # Cursor management
├── console.h/.cpp                # Terminal input/output
├── read.h/.cpp                   # File reading
├── write.h/.cpp                  # File writing
├── language.h/.cpp               # Language recognition
├── runner.h/.cpp                 # Compilation and execution
├── fileIO.h/.cpp                 # File input/output
├── platform.h/.cpp               # Terminal compatibility layer
├── conioCrossPlatform.h/.cpp     # Portable `_getch` for Windows/Linux
└── SyntaxHighlighting.h
```

---

## 📋 Requirements

- **Windows** or **Linux**
- **g++ (MinGW)** to compile the sources
- To use `c` / `cr`, a C++ compiler reachable from the terminal is required

---

## 🚀 Build

```bash
git clone -b v0.0.8a https://github.com/aleessandrodev/INIDE-terminal_based_IDE.git
cd INIDE-terminal_based_IDE
g++ *.cpp -o inide.exe
```

---

## 🛣️ Roadmap

- [x] VIM-inspired editor
- [x] Compile and run from the editor
- [x] Built-in console
- [x] Syntax highlighting
- [ ] Undo / Redo
- [x] Copy / Paste
- [ ] Multiple cursors
- [x] Linux and macOS support

---

## 🤝 Contributing

1. **Fork** the project
2. Create a branch (`git checkout -b feature/feature-name`)
3. Commit your changes (`git commit -m "Add feature-name"`)
4. Push to the branch (`git push origin feature/feature-name`)
5. Open a **Pull Request**

For bugs or suggestions, open an [issue](https://github.com/aleessandrodev/INIDE/issues).

---

## 📄 License

Distributed under the **MIT** license. See the `LICENSE` file.

---

## 👤 Author

**Alessandro** — [@aleessandrodev](https://github.com/aleessandrodev)

---

<div align="center">

If you like the project, leave a ⭐

</div>
