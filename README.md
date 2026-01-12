Steganography

📌 Description

The Steganography project is a command-line application developed in C that securely hides a secret file inside a BMP image using the Least Significant Bit (LSB) technique. It supports both encoding and decoding operations and ensures data integrity using a magic string and file metadata.

This project demonstrates low-level file handling, bitwise operations, and modular programming in C.

⚙️ Features

Hide any type of secret file inside a BMP image

Extract hidden data accurately from stego images

LSB-based image steganography implementation

Magic string verification for data authenticity

Command-line argument based execution

🛠 Technologies Used

Language: C Programming

Concepts: File Handling, Bitwise Operations, Structures

Compiler/IDE: GCC / Code::Blocks / DevC++

Image Format: BMP

📂 Project Structure

Steganography/
├── main.c
├── encode.c / encode.h
├── decode.c / decode.h
├── types.h
├── common.h
└── README.md

▶️ Usage

Compile the program:

gcc *.c -o steganography


Encoding:

./steganography -e source.bmp secret.txt stego.bmp


Decoding:

./steganography -d stego.bmp output


📚 Learning Outcomes

Understanding LSB steganography techniques

Bitwise manipulation and binary data handling

Advanced file I/O operations in C

Command-line argument processing

Modular and structured program design

🚧 Limitations

Works only with BMP image format

No encryption applied to secret data

Console-based application

👨‍💻 Author

Amulya M

📜 License

Open-source and intended for educational purposes
