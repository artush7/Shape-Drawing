# Shape Drawing System

This project implements a simple command-driven system for creating and drawing
geometric shapes (lines, triangles, rectangles, squares) on a canvas widget.

# Requirements

- Qt (with `qmake`)
- g++ (C++17 or newer)
- make
- POSIX environment (Linux, macOS,or WSL on Windows)

# How to Compile and Run

0. Clone the repository to your local machine, Run `(git clone https://github.com/artush7/Shape-Drawing)`.

1. Open a terminal and go to the project directory.
2. If a Makefile does not exist, Run `qmake` or `qmake project.pro` to generate the Makefile.
3. Run `make` to compile the project.
4. Run `make run` to start the program.

# Usage

- You can create shapes (lines, rectangles, squares, triangles) and connect them using commands.
- When specifying line coordinates, it is recommended to use longer lines (length > 50) for better visibility on the canvas.
- You can also execute a file containing multiple commands using `execute_file -file_path {filename}`.


# Example Commands

- create_rectangle -name {rect} -coord_1 {-30,-20} -coord_2 {-30,-40} -coord_3 {-70,-40} -coord_4 {-70,-20}
- create_square -name {square} -coord_1 {30,20} -coord_2 {30,40} -coord_3 {50,40} -coord_4 {50,20}
- create_line -name {line} -coord_1 {70,-30} -coord_2 {90,-10}
- connect -object_name_1 {square} -object_name_2 {triangle}
- execute_file -file_path {my_commands.txt}

# Known Issues

This project was created by a beginner, so it may contain any mistakes or imperfections.

- The architectural design is not optimal in some parts.
- Code may be messy or unnecessarily complex in places.
- Some calculations or validations are simplified or approximate.
- Edge cases are not always handled.
- Error messages could be clearer.

# Development Environment

- This project was developed using **VS Code**.
- For convenience, the project includes my personal VS Code settings, so if you also use VS Code, you can keep them to simplify setup.
