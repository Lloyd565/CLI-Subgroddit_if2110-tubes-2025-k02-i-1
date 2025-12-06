# Groddit

**IF2110 Algoritma dan Pemrograman 2**  

## Contributors

**Kelompok K02-I**

| Name | NIM |
|------|-----|
| Zeki Amani | 13524082 |
| Renuno Yuqa Frinardi | 13524080 |
| Richard Samuel Simanullang | 13524112 |
| Aurelia Jennifer Gunawan | 13524089 |
| Stefani Angeline Oroh | 13524064 |

---


##  Overview

Groddit is a Command-Line Interface (CLI) based discussion forum system. Groddit is simulated as an internal communication platform for the fictional organization Gro Industries. The main problem being solved is building a simple social media application that allows users to interact through posting content, nested comments, voting system, and social networking. All features are implemented using Abstract Data Types (ADT) in C programming language. 

##  Project Structure

```
IF2110-Tubes-01/
├── README.md
├── Makefile
├── .gitignore
├── bin/                          # Compiled executables
├── build/                        # Object files (.o)
├── src/                          # Source files
│   ├── main.c
│   ├── main.h
│   ├── adt/                      # Abstract Data Types
│   ├── core/                     # Core application logic
│   └── utils/                    # Utility functions
├── config/                       # Configuration files
└── docs/                         # Documentation
```
## Installation

### Prerequisites
- GCC compiler (recommended: GCC 9.0+)
- Make utility
- Linux/WSL/macOS environment

### Build Instructions

1. **Clone the repository**
```bash
git clone https://github.com/Labpro-22/if2110-tubes-2025-k02-i-1.git
cd if2110-tubes-2025-k02-i-1
```

2. **Compile the project**
```bash
make
```

3. **Run the program**
```bash
make run
```

4. **Clean build files**
```bash
make clean
```

##  Usage

### Starting the Program

```bash
./bin/main
```

1. **Load Your Config**<br>
if you dont have config yet, create a new folder for config and use it
```
Masukkan folder konfigurasi untuk dimuat:____
```

1. **Use "REGISTER" to Create Account**
```
>> REGISTER;
```

2. **Use LOGIN to Authenticate**
```
>> LOGIN
```

3. **Use "HELP" to See Command List** 
```
>> HELP
```
4. **Enjoy the Program**