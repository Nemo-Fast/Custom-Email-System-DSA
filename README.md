# Custom Email Management System

A fully functional, terminal-based email client built entirely from scratch in C++. 

This project was developed to practically apply Advanced Data Structures. Instead of relying on standard library containers, all core mechanics—from priority sorting to social-graph-based spam filtering—are powered by custom-built data structures.

## 🚀 Core Features & Architecture
* **Social Graph Spam Filter:** Uses an Adjacency Matrix (`SocialGraph`) to map user connections. Emails from users with weak or no mutual connections, containing flagged keywords, are automatically routed to Spam.
* **Priority Inbox:** Utilizes a custom **Max-Heap** (`Email_MaxHeap`) to instantly surface the highest-priority emails to the top of the user's dashboard.
* **Smart Navigation:** Employs a **Doubly Linked List** (`DL_List`) to allow users to seamlessly page through their inbox, reading previous and next emails without losing state.
* **Undo Functionality:** Uses a **Stack** (`Stack`) to store recently deleted emails, allowing users to instantly restore them to their inbox.
* **Outbox Processing:** Implements a custom **Queue** (`Queue`) to handle outgoing emails, ensuring they are processed and routed to the correct recipients in the exact order they were sent.
* **Fast User Lookups:** Built a **Binary Search Tree** (`User_BST`) to store and retrieve user profiles and contacts in `O(log n)` time.

## 🛠️ Tech Stack
* **Language:** C++
* **Storage:** File I/O (CSV parsing for Users, Emails, and Graph connections)

## 💻 How to Run Locally
1. Clone this repository.
2. Ensure `users.txt`, `emails.txt`, `social_graph.txt`, and `spam_words.txt` are located in the same directory as the executable.
3. Compile the `.cpp` file using any standard C++ compiler (e.g., `g++ main.cpp -o email_sys`).
4. Run the executable to access the Momin's Gmail System dashboard.
