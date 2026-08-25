# C GUI Calculator 🧮

A simple **Graphical User Interface (GUI) Calculator built using C and GTK 3**. This project was created as a learning project to understand GUI development, event handling, and mathematical operations in C.

## ✨ Features

* Basic arithmetic operations:

  * Addition `+`
  * Subtraction `−`
  * Multiplication `×`
  * Division `÷`
* Decimal calculations
* Percentage `%`
* Sign change `+/-`
* Backspace `⌫`
* Clear `AC`
* Square root `√`
* Square `x²`
* Power `xʸ`
* Division-by-zero error handling
* Calculation history
* Clear history
* GUI-based button controls

## 🛠️ Technologies Used

* **C**
* **GTK 3**
* **GCC**
* **Linux / Ubuntu**

## 📁 Project Structure

```text
c-gui-calculator/
├── calculator.c
├── .gitignore
└── README.md
```

## ⚙️ Installation

### 1. Install GTK 3

On Ubuntu/Debian:

```bash
sudo apt update
sudo apt install libgtk-3-dev
```

### 2. Clone the Repository

```bash
git clone https://github.com/KamranKhan2k24/c-gui-calculator.git
cd c-gui-calculator
```

## ▶️ Compile and Run

Compile the calculator using:

```bash
gcc calculator.c -o calculator $(pkg-config --cflags --libs gtk+-3.0) -lm
```

Run it:

```bash
./calculator
```

## 🖥️ How It Works

The application uses **GTK 3** to create the graphical interface. Each calculator button is connected to an event handler that processes the user's input and performs the required mathematical operation.

The program also maintains a calculation history that is displayed within the GUI.

## 📌 Purpose

This project was developed to practice:

* C programming
* GTK GUI development
* Event-driven programming
* Functions and callbacks
* Mathematical operations
* Error handling
* Git and GitHub

## 🚀 Future Improvements

* Scientific calculator mode
* Keyboard shortcuts
* Dark/light themes
* More advanced mathematical functions
* Improved responsive UI
* Persistent calculation history

## 👨‍💻 Author

**Kamran Khan**

Built with C and GTK 3 on Ubuntu Linux.
