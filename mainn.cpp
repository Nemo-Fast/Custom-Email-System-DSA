#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>// i used timestamo in heap
#include <cstdlib>// this was needed for atoi for connversion


using namespace std;


class Email {
public:
    string emailId, sender, receiver, subject, content, timestamp, folder,attachment;
    bool isRead, isSpam,isStarred;
    int priority;

    Email() {//default for basic val
        priority = 0;
        isRead = false;
        isSpam = false;
        isStarred = false;
        attachment = "None";
    }

    Email(string id, string sen, string rec, string sub, string con, string time, bool read, bool spam, int prio, string fold, string attach = "None", bool starred = false) {//attachment and star are off for ease

        emailId = id;
        sender = sen;
        receiver = rec;
        subject = sub;
        content = con;
        timestamp = time;
        isRead = read;
        isSpam = spam;
        priority = prio;
        folder = fold;
        attachment = attach;
        isStarred = starred;
    }

    void displaySome() const {
        
        cout << "  [" << priority << "] ";

        
        if (isRead) {
            cout << " ";
        }
        else {
            cout << "*";
        }

        
        if (isStarred) {
            cout << "[STARRED EMAIL VIP] ";
        }
        else {
            cout << " ";
        }

        cout << "From: " << sender
            << "\n      Subject: " << subject
            << "\n      Content: " << content.substr(0, 25) << "..." << endl;//only 25 chars cuz we only need to show a snippet
    }

    void displayFull() const {//this is for full view
        cout << "\n------------------------------------------------" << endl;//seprator
        cout << "ID: " << emailId << endl;
        cout << "From: " << sender << endl;
        cout << "To: " << receiver << endl;
        cout << "Subject: " << subject << endl;
        cout << "Priority: " << priority << endl;
        cout << "Status: " << (isRead ? "Read" : "Unread") << (isStarred ? ", Starred" : "") << endl;
        cout << "Attachment: " << attachment << endl;
        cout << "Content:\n" << content << endl;
        cout << "------------------------------------------------" << endl;
    }
};



class Email_MaxHeap {
private:
    vector<Email> data;

    void swap(Email& a, Email& b) {
        Email temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {//this is to bring it up the most proirty one
        while (index > 0) {
            int par_index = (index - 1) / 2;
            if (data[index].priority > data[par_index].priority) {
                swap(data[index], data[par_index]);
                index = par_index;
            }
            else {
                break;
            }
        }
    }

    void heapifyDown(int index) {//this is to push down the low prio ones
        int LChild = 2 * index + 1;
        int RChild = 2 * index + 2;
        int largest = index;
        int size = (int)data.size();

        if (LChild < size) {
            if (data[LChild].priority > data[largest].priority) largest = LChild;
        }
        if (RChild < size) {
            if (data[RChild].priority > data[largest].priority) largest = RChild;
        }

        if (largest != index) {
            swap(data[index], data[largest]);
            heapifyDown(largest);
        }
    }

public:
    Email_MaxHeap() {}
    bool isEmpty() const {
        return data.empty(); 
    }
    void insert(Email value) {
        data.push_back(value);
        heapifyUp((int)data.size() - 1);
    }
    Email peek() {
        if (!isEmpty()) 
           return data[0];//top prio email

        return Email();
    }

    void displayTop() {//display top prio emaiil ive added names with display for clarity
        if (isEmpty()) {
            cout << "  (No Priority Emails koi zroori hi nhi)" << endl;
            return;
        }
        cout << "  [HIGHEST PRIORITY VIP MAIL IS]: " << endl;
        data[0].displaySome();
    }
};

class TimeStamp_MaxHeap {
private:
    vector<Email> data;

    void swap(Email& a, Email& b) {
        Email temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {//this is to bring up the most recent one
        while (index > 0) {
            int par_index = (index - 1) / 2;
            if (data[index].timestamp > data[par_index].timestamp) {
                swap(data[index], data[par_index]);
                index = par_index;
            }
            else break;
        }
    }
public:
    void insert(Email value) {
        data.push_back(value);
        heapifyUp((int)data.size() - 1);
    }
    void displayLatest() {
        if (!data.empty()) {
            cout << "  [NEWEST EMAIL the number one is]: " << data[0].subject << " (" << data[0].timestamp << ")" << endl;
        }
    }
};

template <typename K, typename V>
struct KVPair {//an alternative to map
    K key;
    V value;
};

template <typename K, typename V>
class Basic_Map {
private:
    vector<KVPair<K, V>> pairs;

public:
    void insert(K key, V value) {
        for (int i = 0; i < (int)pairs.size(); i++) {//if we have key update
            if (pairs[i].key == key) {
                pairs[i].value = value;
                return;
            }
        }
        
        pairs.push_back({ key, value });//just add new
    }

    
    bool get(K key, V& outValue) const {//get value by key
        for (int i = 0; i < (int)pairs.size(); i++) {
            if (pairs[i].key == key) {
                outValue = pairs[i].value;
                return true;
            }
        }
        return false;
    }

    
    V& operator[](K key) {//overload so whenever we do map[key] it works it makes it easier and the same as std map
        for (int i = 0; i < (int)pairs.size(); i++) {
            if (pairs[i].key == key) {
                return pairs[i].value;
            }
        }
        
        pairs.push_back({ key, V() });//default value if not found
        return pairs.back().value;
    }

    bool contains(K key) const {//check if key exists
        for (int i = 0; i < (int)pairs.size(); i++) {
            if (pairs[i].key == key)
                return true;
        }
        return false;
    }
};

template <typename T>
struct Node {
    T data;
    Node* next;
    Node(T val) { 
        data = val;
        next = nullptr;
    }
};

template <typename T>
class SL_List {//no need for comments here its basic linked list as done in class
private:
    Node<T>* head;
    Node<T>* tail;
public:
    SL_List() {
        head = nullptr;
        tail = nullptr; 
    }

    bool isEmpty() const {
        return head == nullptr; 
    }

    void insertAtTail(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (isEmpty()) {
            head = newNode;
            tail = newNode; 
        }
        else {
            tail->next = newNode;
            tail = newNode; 
        }
    }

    void insertAtHead(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (isEmpty()) { head = newNode; tail = newNode; }
        else { newNode->next = head; head = newNode; }
    }

    void displayAll() const {
        if (isEmpty()) {
            cout << "  (Folder Contains Nothing)" << endl;
            return;
        }
        Node<T>* temp = head;
        while (temp != nullptr) {
            temp->data.displaySome();
            temp = temp->next;
        }
    }

    Node<T>* getHead() const {
        return head;
    }

    T getFirst() {//this basicllay returns first element data
        if (!isEmpty()) 
            return head->data;
        return T();
    }

    void deletefromhead() {//removes first node
        if (!isEmpty()) {
            Node<T>* temp = head;
            head = head->next;
            if (head == nullptr) 
                tail = nullptr;
        }
    }

    int getSize() const {// to see how many emails in folder
        int count = 0;
        Node<T>* temp = head;
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    void clear() {//make folder empty
        head = nullptr;
        tail = nullptr;
    }
};

template <typename T>
class Stack {///again basic stack 
private:
    vector<T> data;
public:
    Stack() {}

    bool isEmpty() const {
        return data.empty(); 
    }
    void push(const T& item) {
        data.push_back(item); 
    }
    T pop() {
        if (!isEmpty()) {
            T val = data.back();
            data.pop_back();
            return val;
        }
        return T();
    }
    T peek() const {
        if (!isEmpty())
            return data.back();//top element
        return T();
    }
};

template <typename T>
class Queue {//basic queue circ is more efficient plus i can resize
private:
    vector<T> data;
    int front, rear, capacity, count;

    void resize() {
        int newCapacity = capacity * 2;
        vector<T> newData(newCapacity);
        int j = 0;
        for (int i = 0; i < count; i++) {
            newData[j] = data[(front + i) % capacity];//saves the order
            j++;
        }
        data = newData;
        capacity = newCapacity;
        front = 0;
        rear = count - 1;
    }

public:
    Queue(int startSize = 10) {//we started small and we can resize
        capacity = startSize;
        data.resize(capacity);
        front = 0;
        rear = -1;
        count = 0;
    }
    bool isEmpty() const { 
        return count == 0;
    }
    void enqueue(const T& item) {
        if (count == capacity)
            resize();//if full double it
        rear = (rear + 1) % capacity;
        data[rear] = item;
        count++;
    }
    T dequeue() {
        if (!isEmpty()) {
            T item = data[front];
            front = (front + 1) % capacity;
            count--;
            return item;
        }
        return T();
    }
    T peek() const {
        if (!isEmpty())
            return data[front];
        return T();
    }
};

template <typename T>
struct DNode {//it has prev and next pointers
    T data;
    DNode* next;
    DNode* prev;
    DNode(T val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

template <typename T>
class DL_List {
private:
    DNode<T>* head; 
    DNode<T>* tail;
    DNode<T>* current;
public:
    DL_List() { 
        head = nullptr;
        tail = nullptr;
        current = nullptr;
    }

    bool isEmpty() const {
        return head == nullptr; 
    }

    void insertAtTail(T val) {
        DNode<T>* newNode = new DNode<T>(val);
        if (isEmpty()) { 
            head = newNode;
            tail = newNode;
            current = head;
        }
        else { 
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void startnav() {//start from head
        current = head;
    }

    void showCurrent() {
        if (current) {
            current->data.displayFull();
        }
        else cout << "  No email is selected rn." << endl;
    }

    T* getCurrentData() {
        if (current)
           return &(current->data);
        return nullptr;
    }

    void next() {
        if (current && current->next) {
            current = current->next;
            cout << "  -> Next Email is:" << endl;
            showCurrent();
        }
        else {
            cout << "  (No more emails)" << endl;
        }
    }

    void prev() {
        if (current && current->prev) {
            current = current->prev;
            cout << "  <- Previous Email was:" << endl;
            showCurrent();
        }
        else {
            cout << "  (this is the start)" << endl;
        }
    }

    void loadFromSingly(SL_List<T>& list) {//we are loading from singly linked list to doubly for navigation
        head = nullptr; tail = nullptr; current = nullptr;
        Node<T>* temp = list.getHead();
        while (temp != nullptr) {
            insertAtTail(temp->data);
            temp = temp->next;
        }
        startnav();
    }
};

template <typename T>
class CL_List {//this is for activity log
private:
    Node<T>* head;
public:
    CL_List() { 
        head = nullptr; 
    }

    bool isEmpty() const {
        return head == nullptr; 
    }

    void insert(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (isEmpty()) {
            head = newNode;
            newNode->next = head;
        }
        else {
            Node<T>* temp = head;
            while (temp->next != head) { temp = temp->next; }
            temp->next = newNode; newNode->next = head;
        }
    }
    void display() {
        if (isEmpty()) { 
        cout << "  (No recent activity till now nothing to show)" << endl;
        return;
        }
        Node<T>* temp = head;
        do {
            cout << "  > " << temp->data << endl;
            temp = temp->next;
        } while (temp != head);//do while loop cuz first display afetrwards check
    }
};


struct Contact_Node {//special node for bst
    string username;
    Contact_Node* left;
    Contact_Node* right;
    Contact_Node(string name) {
        username = name;
        left = nullptr;
        right = nullptr;
    }
};

class Contact_BST {//basic bst for contacts
private:
    Contact_Node* root;

    Contact_Node* Rinsert(Contact_Node* node, string name) {
        if (node == nullptr) 
            return new Contact_Node(name);
        if (name < node->username) 
            node->left = Rinsert(node->left, name);
        else if (name > node->username)
            node->right = Rinsert(node->right, name);
        return node;
    }
    void Rinorder(Contact_Node* node) {
        if (node != nullptr) {
            Rinorder(node->left);
            cout << " - " << node->username << endl;
            Rinorder(node->right);
        }
    }
public:
    Contact_BST() {
        root = nullptr; 
    }
    void addContact(string name) {
        root = Rinsert(root, name); 
    }
    void displayContacts() {
        if (root == nullptr)
            cout << "  (No contacts are made yet)" << endl;
        else Rinorder(root);
    }
};

class Email_Folder {
public:
    string name;
    SL_List<Email> emails;
    Email_Folder(string n = "Folder") {//initialize with name
        name = n;
    }
    void addEmail(Email e) {
        emails.insertAtHead(e); 
    }
    void show() {
        cout << "\n--- " << name << " ---" << endl;
        emails.displayAll();
    }
};

class User {
public:
    string userId, username, email, password, createdDate, lastLogin;

    // all the folders we need
    Email_Folder inbox;
    Email_Folder sent;
    Email_Folder drafts;
    Email_Folder trash;
    Email_Folder spam;
    Email_Folder starred;

    // the 2 heaps
    Email_MaxHeap prioinbox;
    TimeStamp_MaxHeap tsinbox;

    Stack<Email> Del_Emailstack;//undo redo
    CL_List<string> ActLog;
    string RecContacts[10];
    int ConCount;
    Contact_BST contacts;

    User() {  
        inbox.name = "Inbox";
        sent.name = "Sent";
        drafts.name = "Drafts";
        trash.name = "Trash";
        spam.name = "Spam";
        starred.name = "Starred";
        ConCount = 0;
    }

    
    User(string uid, string uname, string uemail, string pass, string created, string last) {
        userId = uid;
        username = uname;
        email = uemail;
        password = pass;
        createdDate = created;
        lastLogin = last;

        inbox.name = "Inbox";
        sent.name = "Sent";
        drafts.name = "Drafts";
        trash.name = "Trash";
        spam.name = "Spam";
        starred.name = "Starred";

        ConCount = 0;
    }

    void display() {
        
        cout << "User: " << username << " (" << email << ")" << endl;
    }

    void addLog(string action) {
        ActLog.insert(action + " at " + to_string(time(0)));//to_string will convert time to string
    }

    void AddRecContact(string contactName) {//only for 10 contacts
        if (ConCount < 10) {
            RecContacts[ConCount++] = contactName;
        }
        else {
            for (int i = 1; i < 10; i++) 
            RecContacts[i - 1] = RecContacts[i];//shift left
            RecContacts[9] = contactName;
        }
        contacts.addContact(contactName);
    }
};



struct User_Node {
    User* data;
    User_Node* left;
    User_Node* right;
    User_Node(User* val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class User_BST {
private:
    User_Node* root;
    int countNodes(User_Node* node) {//count total users
        if (node == nullptr) return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }
    void listUsers(User_Node* node, ofstream& file) {//show all users inorder
        if (node != nullptr) {
            listUsers(node->left, file);
            file << " - " << node->data->username << endl;
            listUsers(node->right, file);
        }
    }
    friend void exportData(User_BST& userDB);//friend so it can access root

public:
    User_BST() { 
        root = nullptr; 
    }
    void insert(User* val);
    User* search(string username);
    User* searchByEmail(string email);
    int getTotalUsers() { 
        return countNodes(root);
    }
};

void bst_insert(User_Node*& node, User* val) {
    if (node == nullptr) {
        node = new User_Node(val);
        return;
    }
    if (val->username < node->data->username)
        bst_insert(node->left, val);
    else if (val->username > node->data->username)
        bst_insert(node->right, val);
}

User* bst_search(User_Node* node, string username) {
    if (node == nullptr)
        return nullptr;
    if (username == node->data->username)
        return node->data;
    if (username < node->data->username)
        return bst_search(node->left, username);
    else return bst_search(node->right, username);
}

User* bst_searchByEmail(User_Node* node, string email) {
    if (node == nullptr) 
        return nullptr;
    if (email == node->data->email)
        return node->data;
    User* found = bst_searchByEmail(node->left, email);
    if (found != nullptr)
        return found;
    return bst_searchByEmail(node->right, email);
}
//we are using wrapper functions for bst operations because root is private
void User_BST::insert(User* val) { 
    bst_insert(root, val); 
}

User* User_BST::search(string username) {
    return bst_search(root, username); 
}
User* User_BST::searchByEmail(string email) {
    return bst_searchByEmail(root, email); 
}


class SocialGraph {
private:
    vector<string> userNames;
    vector<vector<int>> adjMatrix;
    int userCount;
    
    Basic_Map<string, int> nameToIndex;

public:
    SocialGraph() {
        userCount = 0; 
    }

    int getUserIndex(string name) const {
        
        int index;
        if (nameToIndex.get(name, index)) {
            return index;
        }
        return -1;
    }

    void addUser(string name) {
        if (getUserIndex(name) == -1) {
            userNames.push_back(name);
            
            nameToIndex.insert(name, userCount);

            userCount++;
            adjMatrix.resize(userCount);
            for (int i = 0; i < userCount; i++) {
                adjMatrix[i].resize(userCount, 0);//initialize with 0
            }
        }
    }

    void addConnection(string user1, string user2, int strength) {
        int u1 = getUserIndex(user1);
        int u2 = getUserIndex(user2);
        if (u1 != -1 && u2 != -1) {//since this is undirected graph we update both
            adjMatrix[u1][u2] = strength;
            adjMatrix[u2][u1] = strength;
        }
    }

    void showConnections(string user) const {
        int uIndex = getUserIndex(user);
        if (uIndex == -1) { 
            cout << "User was not found." << endl; return;
        }
        cout << "These are the Connections for " << user << ":" << endl;
        for (int i = 0; i < userCount; i++) {
            if (adjMatrix[uIndex][i] > 0) {//there is a connection
                cout << " - " << userNames[i] << " (Strength is (Closeness): " << adjMatrix[uIndex][i] << ")" << endl;
            }
        }
    }

    void recommendFriends(string user) {
        int uIndex = getUserIndex(user);
        if (uIndex == -1) {
            cout << "User was not found." << endl; return;
        }

        cout << "These are the Friend Recommendations for " << user << ":" << endl;
        bool found = false;

        for (int r = 0; r < userCount; r++) {
            if (r == uIndex)
                continue;
            if (adjMatrix[uIndex][r] > 0)
                continue;

            for (int m = 0; m < userCount; m++) {//mutual freinds because friends of friends
                if (adjMatrix[uIndex][m] > 0 && adjMatrix[m][r] > 0) {
                    cout << " - " << userNames[r] << " (Mutual Friend(Common Freind): " << userNames[m] << ")" << endl;
                    found = true;
                    break;
                }
            }
        }
        if (!found) 
            cout << "  (No recommendations available sorry )" << endl;
    }
    
    int findstrength(string user1, string user2) {
        int u1 = getUserIndex(user1);
        int u2 = getUserIndex(user2);
        if (u1 != -1 && u2 != -1) {
            
            if (adjMatrix[u1][u2] > 0) 
                return adjMatrix[u1][u2];

            
            for (int m = 0; m < userCount; m++) {
                if (adjMatrix[u1][m] > 0 && adjMatrix[m][u2] > 0) {
                    
                    return 3;//medium strength for mutual friend
                }
            }
        }
        return 0;
    }
};


vector<string> universalspamwords;
Queue<Email> Email_sendQueue;

vector<string> systemSettings;//i added as per requirement 


bool isSpamEmail(string content, SocialGraph& graph, string sender, string receiver) {
    string sName = "", rName = "";
    for (int i = 0; i < (int)sender.length(); i++) {//get sender name
        if (sender[i] == '@') 
            break;
        sName += sender[i]; 
    }
    for (int i = 0; i < (int)receiver.length(); i++) {//get receiver name
        if (receiver[i] == '@')
            break;
        rName += receiver[i]; 
    }

    int strength = graph.findstrength(sName, rName);

    if (strength >= 5) {//strong connection no spam
        return false;
    }


    for (int i = 0; i < (int)universalspamwords.size(); i++) {//check spam words
        if (content.find(universalspamwords[i]) < content.length())
            return true;
    }   
    return false;
}

void saveUserToFile(const User* user) {
    ofstream file("users.txt", ios::app);//open in append mode
    if (!file.is_open())
        return;
    file << endl << user->userId << "," << user->username << "," << user->email << ","
        << user->password << "," << user->createdDate << "," << user->lastLogin;
    file.close();
}

void saveEmailToFile(const Email& e) {//self explanatory
    ofstream file("emails.txt", ios::app);
    if (!file.is_open()) 
        return;
    file << endl << e.emailId << "," << e.sender << "," << e.receiver << ","
        << e.subject << "," << e.content << "," << e.timestamp << ","
        << (e.isRead ? "true" : "false") << "," << (e.isSpam ? "true" : "false") << ","
        << e.priority << "," << e.folder << "," << e.attachment << "," << (e.isStarred ? "true" : "false");
    file.close();
}

void exportData(User_BST& userDB) {//export report of all users
    ofstream report("report.txt");
    if (!report.is_open()) {
        cout << "Error creating report." << endl; return; 
    }

    report << "This is the system report" << endl;
    report << "Generated on: " << time(0) << endl;
    report << "Total Users: " << userDB.getTotalUsers() << endl;

    report << "\n--- User List ---" << endl;
    userDB.listUsers(userDB.root, report);

    report.close();
    cout << "Report has been exported to 'report.txt'." << endl;
}

void loadEmailsFromFile(string filename, User_BST& userDatabase) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << endl;
        return; 
    }

    string line;
    getline(file, line);//skip header

    while (getline(file, line)) {
        string id, sender, receiver, subject, content, timeStr, readStr, spamStr, prioStr, folder, attach, starStr;
        string currentPart = "";
        int columnCount = 0;

        for (int i = 0; i <= (int)line.length(); i++) {//parse csv comma separated columns
            bool isEndOfLine = (i == (int)line.length());//check end of line
            bool isComma = (!isEndOfLine && line[i] == ',');//check comma

            if (isEndOfLine || isComma) {
                if (columnCount == 0) id = currentPart;
                else if (columnCount == 1) sender = currentPart;//assign based on column
                else if (columnCount == 2) receiver = currentPart;
                else if (columnCount == 3) subject = currentPart;
                else if (columnCount == 4) content = currentPart;
                else if (columnCount == 5) timeStr = currentPart;
                else if (columnCount == 6) readStr = currentPart;
                else if (columnCount == 7) spamStr = currentPart;
                else if (columnCount == 8) prioStr = currentPart;
                else if (columnCount == 9) folder = currentPart;
                else if (columnCount == 10) attach = currentPart;
                else if (columnCount == 11) starStr = currentPart;
                columnCount++; currentPart = "";
            }
            else { currentPart += line[i]; }
        }

        bool read = (readStr == "true" || readStr == "1");
        bool spam = (spamStr == "true" || spamStr == "1");
        bool starred = (starStr == "true" || starStr == "1");
        int prio = 0;
        if (prioStr != "") 
            prio = atoi(prioStr.c_str());//convert to int
        if (attach == "")
            attach = "None";

        Email newEmail(id, sender, receiver, subject, content, timeStr, read, spam, prio, folder, attach, starred);

        string senderName = "", receiverName = "";
        for (int i = 0; i < (int)sender.length(); i++) {//get sender name
            if (sender[i] == '@')
                break;
            senderName += sender[i]; 
        }
        for (int i = 0; i < (int)receiver.length(); i++) {//get receiver name
            if (receiver[i] == '@') 
                break;
            receiverName += receiver[i]; 
        }

        User* senderObj = userDatabase.search(senderName);
        if (senderObj != nullptr) {
            senderObj->sent.addEmail(newEmail);
            if (folder == "drafts")
                senderObj->drafts.addEmail(newEmail);
        }

        User* receiverObj = userDatabase.search(receiverName);
        if (receiverObj != nullptr) {
            if (starred) 
                receiverObj->starred.addEmail(newEmail);

            if (folder == "inbox") {
                receiverObj->inbox.addEmail(newEmail);
                receiverObj->prioinbox.insert(newEmail);
                receiverObj->tsinbox.insert(newEmail);
            }
            else if (folder == "spam") 
                receiverObj->spam.addEmail(newEmail);
            else if (folder == "trash")
                receiverObj->trash.addEmail(newEmail);
        }
    }
    file.close();
    cout << "Emails have been loaded congragulations." << endl;
}

void loadUsersFromFile(string filename, User_BST& userTree, SocialGraph& graph) {//same csv parsing logic
    ifstream file(filename);
    if (!file.is_open()) return;
    string line;
    getline(file, line);
    while (getline(file, line)) {
        string id, username, email, pass, created, last;
        string currentPart = "";
        int columnCount = 0;
        for (int i = 0; i <= (int)line.length(); i++) {
            bool isEndOfLine = (i == (int)line.length());
            bool isComma = (!isEndOfLine && line[i] == ',');
            if (isEndOfLine || isComma) {
                if (columnCount == 0) id = currentPart;
                else if (columnCount == 1) username = currentPart;
                else if (columnCount == 2) email = currentPart;
                else if (columnCount == 3) pass = currentPart;
                else if (columnCount == 4) created = currentPart;
                else if (columnCount == 5) last = currentPart;
                columnCount++; currentPart = "";
            }
            else { currentPart += line[i]; }
        }
        User* newUser = new User(id, username, email, pass, created, last);
        userTree.insert(newUser);
        graph.addUser(username);
    }
    file.close();
    cout << "Users loaded congragulations." << endl;
}

void loadSocialGraph(string filename, SocialGraph& graph) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << endl
            ; return;
    }
    string line;
    getline(file, line);//skip header
    while (getline(file, line)) {
        string u1, u2, strengthStr, date;
        string currentPart = "";
        int columnCount = 0;
        for (int i = 0; i <= (int)line.length(); i++) {
            bool isEndOfLine = (i == (int)line.length());
            bool isComma = (!isEndOfLine && line[i] == ',');
            if (isEndOfLine || isComma) {
                if (columnCount == 0) u1 = currentPart;
                else if (columnCount == 1) u2 = currentPart;
                else if (columnCount == 2) strengthStr = currentPart;
                else if (columnCount == 3) date = currentPart;
                columnCount++; currentPart = "";
            }
            else { currentPart += line[i]; }
        }
        int strength = 0;
        if (strengthStr != "") strength = atoi(strengthStr.c_str());
        graph.addConnection(u1, u2, strength);
    }
    file.close();
    cout << "Social Graph have been loaded congragulations." << endl;
}

void loadSpamWords(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << endl;
        return;
    }
    string line;
    while (getline(file, line)) {//parse comma separated spam words
        string currentPart = "";
        for (int i = 0; i <= (int)line.length(); i++) {
            bool isEndOfLine = (i == (int)line.length());
            bool isComma = (!isEndOfLine && line[i] == ',');
            if (isEndOfLine || isComma) {
                if (currentPart != "") {
                    universalspamwords.push_back(currentPart);
                }
                currentPart = "";
            }
            else { currentPart += line[i]; }
        }
    }
    file.close();
    cout << "Spam Words have been loaded congragulations." << endl;
}


void processSendingQueue(User_BST& userDB) {
    if (Email_sendQueue.isEmpty())
        return;

    cout << "--- We are Processing Sending Queue ---" << endl;
    while (!Email_sendQueue.isEmpty()) {
        Email e = Email_sendQueue.dequeue();

        string receiverName = "";
        for (int i = 0; i < (int)e.receiver.length(); i++) { 
            if (e.receiver[i] == '@')
                break;
            receiverName += e.receiver[i];
        }

        User* receiver = userDB.search(receiverName);
        if (receiver != nullptr) {
            if (e.isSpam)
                receiver->spam.addEmail(e);//add to spam folder if spam is true
            else {
                receiver->inbox.addEmail(e);
                receiver->prioinbox.insert(e);
                receiver->tsinbox.insert(e);
            }
            saveEmailToFile(e);
            cout << "We have now processed email to: " << receiverName << endl;
        }
    }
}

void composeEmail(User* currentUser, User_BST& userDB, SocialGraph& graph) {
    string toEmail, sub, cont, attach;
    int prio;

    cout << "\n--- COMPOSE EMAIL HERE ---" << endl;
    cout << "To Email Address please: "; cin >> toEmail;

    string toUser = "";
    for (int i = 0; i < (int)toEmail.length(); i++) {//extract username from email
        if (toEmail[i] == '@') 
            break;
        toUser += toEmail[i];
    }

    User* receiver = userDB.search(toUser);
    if (receiver == nullptr)
    { cout << "Error: User '" << toUser << "' not found!" << endl;
    return;
    }

    cout << "Subject: ";
    cin.ignore();
    getline(cin, sub);
    cout << "Content: "; getline(cin, cont);
    cout << "Attachment Name (or type 'None'): ";
    getline(cin, attach);
    cout << "Priority (1-5): ";
    cin >> prio;

    string newId = "E" + to_string(time(0));//generate unique email id
    string timestamp = to_string(time(0));//current time as string

    bool isSpam = isSpamEmail(cont, graph, currentUser->username, toUser);

    int sendOption;
    cout << "1. Send Now\n2. Save Draft\nChoice: ";//send or draft
    cin >> sendOption;

    string targetFolder = (sendOption == 2) ? "drafts" : (isSpam ? "spam" : "inbox");//determine target folder

    string senderEmail = currentUser->username + "@lhr.nu.edu.pk";//construct sender email

    Email e(newId, senderEmail, toEmail, sub, cont, timestamp, false, isSpam, prio, targetFolder, attach, false);//create email object

    if (sendOption == 2) {//save to drafts
        currentUser->drafts.addEmail(e);
        saveEmailToFile(e);
        cout << "Saved to Drafts." << endl;
        return;
    }

    if (isSpam) cout << "(!) Warning: This email was detected as Spam too many spam words." << endl;

    currentUser->sent.addEmail(e);//add to sent folder
    Email_sendQueue.enqueue(e);
    cout << "Email added to sending queue." << endl;

    currentUser->addLog("Sent email to " + toUser);
    currentUser->AddRecContact(toUser);
}

// [
void moveEmail(User* currentUser) {
    cout << "\n--- MOVE EMAIL ---" << endl;
    cout << "Select Source Folder:\n1. Inbox\n2. Sent\n3. Drafts\n4. Trash\n5. Spam\n6. Starred\nChoice: ";//select source folder
    int srcChoice;
    cin >> srcChoice;

    SL_List<Email>* sourceList = nullptr;
    if (srcChoice == 1) sourceList = &currentUser->inbox.emails;
    else if (srcChoice == 2) sourceList = &currentUser->sent.emails;
    else if (srcChoice == 3) sourceList = &currentUser->drafts.emails;
    else if (srcChoice == 4) sourceList = &currentUser->trash.emails;
    else if (srcChoice == 5) sourceList = &currentUser->spam.emails;
    else if (srcChoice == 6) sourceList = &currentUser->starred.emails;
    else {
        cout << "Invalid choice." << endl;
    return;
    }

    if (sourceList->isEmpty()) { cout << "Source folder is empty." << endl; return; }

    cout << "Select Destination Folder:\n1. Inbox\n2. Sent\n3. Drafts\n4. Trash\n5. Spam\n6. Starred\nChoice: ";//select destination folder
    int destChoice;
    cin >> destChoice;

    SL_List<Email>* destList = nullptr;
    if (destChoice == 1) destList = &currentUser->inbox.emails;
    else if (destChoice == 2) destList = &currentUser->sent.emails;
    else if (destChoice == 3) destList = &currentUser->drafts.emails;
    else if (destChoice == 4) destList = &currentUser->trash.emails;
    else if (destChoice == 5) destList = &currentUser->spam.emails;
    else if (destChoice == 6) destList = &currentUser->starred.emails;
    else { cout << "Invalid choice." << endl; return; }

    
    Email e = sourceList->getFirst();
    sourceList->deletefromhead();
    destList->insertAtHead(e);

    cout << "Email moved successfully." << endl;
}

void deleteEmail(User* currentUser) {
    cout << "\n--- DELETE EMAIL (From Inbox) ---" << endl;
    if (currentUser->inbox.emails.isEmpty()) { cout << "Inbox is empty." << endl; return; }//check empty

    Email e = currentUser->inbox.emails.getFirst();
    currentUser->trash.addEmail(e);
    currentUser->inbox.emails.deletefromhead();

    currentUser->Del_Emailstack.push(e);

    currentUser->addLog("Deleted email from " + e.sender);
    cout << "Email '" << e.subject << "' moved to Trash. (Undo Available)" << endl;
}

void emptyTrash(User* currentUser) {
    currentUser->trash.emails.clear();
    cout << "Trash emptied successfully." << endl;
}

void undoDelete(User* currentUser) {
    if (currentUser->Del_Emailstack.isEmpty()) {
        cout << "Nothing to undo!" << endl;
        return;
    }
    Email restored = currentUser->Del_Emailstack.pop();
    currentUser->inbox.addEmail(restored);
    cout << "Restored email: " << restored.subject << endl;
}

void bulkMoveToTrash(User* currentUser) {
    cout << "\n--- BULK MOVE EMAILS TO TRASH ---" << endl;
    if (currentUser->inbox.emails.isEmpty()) { cout << "Inbox is empty." << endl; return; }

    while (!currentUser->inbox.emails.isEmpty()) {
        Email e = currentUser->inbox.emails.getFirst();
        currentUser->trash.addEmail(e);
        currentUser->inbox.emails.deletefromhead();
    }
    cout << "All inbox emails moved to Trash." << endl;
}

void viewInboxWithNav(User* currentUser) {//navigation through inbox
    DL_List<Email> navList;
    navList.loadFromSingly(currentUser->inbox.emails);
    if (navList.isEmpty()) { cout << "Inbox Empty." << endl; return; }
    cout << "\n--- READING MODE ---" << endl;
    cout << "Commands: n (next), p (prev), r (mark read), s (star), x (exit)" << endl;
    navList.startnav();
    navList.showCurrent();
    char cmd;
    while (true) {
        cout << "> "; cin >> cmd;
        if (cmd == 'n') navList.next();
        else if (cmd == 'p') navList.prev();
        else if (cmd == 'r') {
            Email* e = navList.getCurrentData();
            if (e) { e->isRead = true; cout << "Marked as Read." << endl; }
        }
        else if (cmd == 's') {
            Email* e = navList.getCurrentData();
            if (e) {
                e->isStarred = true;
                currentUser->starred.addEmail(*e);
                cout << "Marked as Starred." << endl;
            }
        }
        else if (cmd == 'x') break;
    }
}

void showStats(User* currentUser) {//display email counts
    cout << "\n--- ACCOUNT STATISTICS ---" << endl;
    cout << "Inbox:  " << currentUser->inbox.emails.getSize() << " emails" << endl;
    cout << "Sent:   " << currentUser->sent.emails.getSize() << " emails" << endl;
    cout << "Drafts: " << currentUser->drafts.emails.getSize() << " emails" << endl;
    cout << "Trash:  " << currentUser->trash.emails.getSize() << " emails" << endl;
    cout << "Spam:   " << currentUser->spam.emails.getSize() << " emails" << endl;
    cout << "Starred:" << currentUser->starred.emails.getSize() << " emails" << endl;
}

void searchInbox(User* currentUser) {//search by keyword
    string keyword;
    cout << "\n--- SEARCH INBOX ---" << endl;
    cout << "Enter keyword (Subject/Content): ";
    cin >> keyword;

    cout << "Search Results:" << endl;
    Node<Email>* temp = currentUser->inbox.emails.getHead();
    bool found = false;
    while (temp != nullptr) {
        if (temp->data.subject.find(keyword) != string::npos ||
            temp->data.content.find(keyword) != string::npos) {
            temp->data.displaySome();
            found = true;
        }
        temp = temp->next;
    }
    if (!found) cout << "No emails found matching '" << keyword << "'." << endl;
}

void userDashboard(User* currentUser, User_BST& userDB, SocialGraph& graph) {//main dashboard menu
    int choice;
    while (true) {
        cout << "\n=== DASHBOARD: " << currentUser->username << " ===" << endl;
        cout << "1. View Inbox (Priority)" << endl;
        cout << "2. View All Inbox" << endl;
        cout << "3. Read Inbox (Nav / Read / Star)" << endl;
        cout << "4. View Sent" << endl;
        cout << "5. View Drafts" << endl;
        cout << "6. View Starred" << endl;
        cout << "7. Compose Email" << endl;
        cout << "8. Search Inbox" << endl;
        cout << "9. Delete Email (Newest)" << endl;
        cout << "10. Undo Last Delete" << endl;
        cout << "11. Empty Trash" << endl;
        cout << "12. Bulk Move Inbox to Trash" << endl;
        cout << "13. View Activity Log" << endl;
        cout << "14. Process Outbox Queue" << endl;
        cout << "15. View Contacts" << endl;
        cout << "16. Friend Recommendations" << endl;
        cout << "17. View Statistics" << endl;
        cout << "18. Move Email" << endl;
        cout << "19. View Trash" << endl;
        cout << "20. View Spam" << endl; 
        cout << "21. Logout" << endl; 
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) currentUser->prioinbox.displayTop();
        else if (choice == 2) currentUser->inbox.show();
        else if (choice == 3) viewInboxWithNav(currentUser);
        else if (choice == 4) currentUser->sent.show();
        else if (choice == 5) currentUser->drafts.show();
        else if (choice == 6) currentUser->starred.show();
        else if (choice == 7) composeEmail(currentUser, userDB, graph);
        else if (choice == 8) searchInbox(currentUser);
        else if (choice == 9) deleteEmail(currentUser);
        else if (choice == 10) undoDelete(currentUser);
        else if (choice == 11) emptyTrash(currentUser);
        else if (choice == 12) bulkMoveToTrash(currentUser);
        else if (choice == 13) currentUser->ActLog.display();
        else if (choice == 14) processSendingQueue(userDB);
        else if (choice == 15) currentUser->contacts.displayContacts();
        else if (choice == 16) graph.recommendFriends(currentUser->username);
        else if (choice == 17) showStats(currentUser);
        else if (choice == 18) moveEmail(currentUser);
        else if (choice == 19) currentUser->trash.show();
        else if (choice == 20) currentUser->spam.show(); 
        else if (choice == 21) break;
    }
}

void registerUser(User_BST& userDB, SocialGraph& graph) {//register new user
    string uid, uname, mail, pass;
    cout << "\n--- REGISTER NEW USER ---" << endl;
    cout << "Enter User ID (e.g. U005): "; cin >> uid;
    cout << "Enter Username (Unique): "; cin >> uname;

    if (userDB.search(uname) != nullptr) {
        cout << "Error: Username exists!" << endl; return;
    }

    cout << "Enter Email: "; cin >> mail;

    
    bool hasAt = false;
    bool hasDot = false;
    for (int i = 0; i < (int)mail.length(); i++) {
        if (mail[i] == '@') hasAt = true;
        if (mail[i] == '.') hasDot = true;
    }
    if (!hasAt || !hasDot) {
        cout << "Error: Invalid Email Format. Must contain '@' and '.'." << endl;
        return;
    }

    cout << "Enter Password: "; cin >> pass;
    string date = "2024-05-20";

    User* newUser = new User(uid, uname, mail, pass, date, date);
    userDB.insert(newUser);
    graph.addUser(uname);
    saveUserToFile(newUser);
    cout << "Registration Successful!" << endl;
}

void forgotPassword(User_BST& userDB) {
    string uname, mail;
    cout << "\n--- PASSWORD RECOVERY ---" << endl;
    cout << "Enter Username: "; cin >> uname;

    User* u = userDB.search(uname);
    if (u == nullptr) {
        cout << "User not found!" << endl;
        return;
    }

    cout << "Enter your Email for verification: "; cin >> mail;

    if (u->email == mail) {
        cout << "Verification Successful. Your Password is: " << u->password << endl;
    }
    else {
        cout << "Email does not match our records." << endl;
    }
}


void welcomeScreen() {
    cout << "========================================" << endl;
    cout << "||                                    ||" << endl;
    cout << "||      MOMINS GMAIL SYSTEM           ||" << endl;
    cout << "||                                    ||" << endl;
    cout << "========================================" << endl;
    cout;
    string dummy;
    cin >> dummy; 
}

void mainMenu(User_BST& userDB, SocialGraph& graph) {
    int choice;
    while (true) {
        cout << "\n=== EMAIL SYSTEM MAIN MENU ===" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "3. Forgot Password" << endl;
        cout << "4. Export Data Report" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter Choice: "; cin >> choice;

        if (choice == 1) {
            string uname, pass;
            cout << "Username: "; cin >> uname;
            cout << "Password: "; cin >> pass;

            User* u = userDB.search(uname);
            if (u != nullptr && u->password == pass) {
                cout << "Login Successful!" << endl;
                userDashboard(u, userDB, graph);
            }
            else cout << "Invalid credentials!" << endl;
        }
        else if (choice == 2) registerUser(userDB, graph);
        else if (choice == 3) forgotPassword(userDB);
        else if (choice == 4) exportData(userDB);
        else if (choice == 5) break;
    }
}

int main() {
    
    systemSettings.push_back("Theme: Dark Mode");//dummy settings
    systemSettings.push_back("Notifications: ON");
    systemSettings.push_back("Max Upload Size: 25MB");

    welcomeScreen(); 

    cout << "--- We are Loading System Data Now ---" << endl;
    User_BST userDatabase;
    SocialGraph socialNetwork;

    loadUsersFromFile("users.txt", userDatabase, socialNetwork);
    loadEmailsFromFile("emails.txt", userDatabase);
    loadSocialGraph("social_graph.txt", socialNetwork);
    loadSpamWords("spam_words.txt");

    mainMenu(userDatabase, socialNetwork);
    return 0;
}