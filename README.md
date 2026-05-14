# C++ Password Manager (CLI)

This is a simple password manager made in C++.

It runs in the terminal and lets users register, login, and store website credentials.

---

##  What it does

- Create a new user account (register)
- Login with username and password
- Save website credentials (like username, site name, password)
- View saved credentials after login
- Delete saved credentials
- Stores everything in text files
- Uses simple encryption for passwords (XOR method)

---

##  What I learned from this

- File handling in C++
- How login systems work
- How data is stored in files
- Basic encryption idea (XOR)
- How to structure a menu-based program
- How to manage user data step by step

---

##  About security

This project uses basic XOR encryption.

It is only for learning purposes.
---

##  Files used

- main.cpp → main code
- data.txt → stores users (auto created)
- credentials.txt → stores saved passwords (auto created)

---

##  How to run

Compile:
g++ main.cpp -o app

Run:
./app 
(Windows: run app.exe)

---

## Future ideas

-Better encryption (real hashing)
-Add password strength checker
-Add GUI version
-Store data in database instead of text files



##  Author

Made by Lakshya choudhary. 

I’m a student learning software and tech by building things.
This project is part of my journey to understand how real applications work under the hood — step by step.
