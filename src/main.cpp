#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdio>
#include <cctype>
#include <vector>
#include <algorithm>
using namespace std;

const char FILE_NAME[] = "practice.dat";
const char TEMP_NAME[] = "temp.dat";
const char CSV_NAME[] = "practice.csv";
const int MAX_RECORDS = 50;
const int MAX_TEXT = 30;

struct FileRecord {
    int type;
    int id;
    char title[MAX_TEXT];
    char composer[MAX_TEXT];
    float goal;
    float done;
    char level;
    int extra;
};

class MyError {
    string message;
public:
    MyError(string m) {
        message = m;
    }
    string what() const {
        return message;
    }
};

inline bool isValidLevel(char c) {
    return c == 'B' || c == 'I' || c == 'A';
}

int readInt(string msg, int low, int high) {
    int n;
    cout << msg;
    cin >> n;
    while (cin.fail() || n < low || n > high) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. " << msg;
        cin >> n;
    }
    cin.ignore(1000, '\n');
    return n;
}

float readFloat(string msg, float low) {
    float n;
    cout << msg;
    cin >> n;
    while (cin.fail() || n < low) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. " << msg;
        cin >> n;
    }
    cin.ignore(1000, '\n');
    return n;
}

string readText(string msg) {
    string s;
    while (true) {
        cout << msg;
        getline(cin, s);
        if (s.length() == 0)
            cout << "Cannot be empty." << endl;
        else if (s.length() >= MAX_TEXT)
            cout << "Too long (maximum 29 characters)." << endl;
        else
            return s;
    }
}

char readLevel() {
    char c;
    while (true) {
        cout << "Enter level (B/I/A): ";
        cin >> c;
        cin.ignore(1000, '\n');
        c = toupper(c);
        if (isValidLevel(c))
            return c;
        cout << "Invalid. ";
    }
}

bool confirm(string msg) {
    char c;
    cout << msg << " (y/n): ";
    cin >> c;
    cin.ignore(1000, '\n');
    return c == 'y' || c == 'Y';
}

template <class T>
T biggerOf(T a, T b) {
    if (a < b)
        return b;
    return a;
}

struct UndoItem {
    int id;
    float oldDone;
};

template <class T>
class Stack {
    T items[20];
    int top;
public:
    Stack() {
        top = 0;
    }
    bool isEmpty() const {
        return top == 0;
    }
    bool isFull() const {
        return top == 20;
    }
    void push(T item) {
        if (!isFull()) {
            items[top] = item;
            top++;
        }
    }
    T pop() {
        top--;
        return items[top];
    }
};

Stack<UndoItem> undoStack;

class Practice {
protected:
    int id;
    string title;
    string composer;
    float goal;
    float done;
    char level;
    static int count;

public:
    Practice() {
        id = 0;
        title = "";
        composer = "";
        goal = 0;
        done = 0;
        level = 'B';
    }

    Practice(int id, string title, string composer, float goal, float done, char level) {
        this->id = id;
        this->title = title;
        this->composer = composer;
        this->goal = goal;
        this->done = done;
        this->level = level;
    }

    Practice(const Practice &p) {
        id = p.id;
        title = p.title;
        composer = p.composer;
        goal = p.goal;
        done = p.done;
        level = p.level;
    }

    virtual ~Practice() {
    }

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getComposer() const { return composer; }
    float getGoal() const { return goal; }
    float getDone() const { return done; }
    char getLevel() const { return level; }

    void setId(int id) { this->id = id; }
    void setDone(float done) { this->done = done; }

    float getPercent() const {
        if (goal <= 0)
            return 0;
        return done / goal * 100;
    }

    virtual int getType() const { return 0; }
    virtual int getExtra() const { return 0; }
    virtual string typeName() const { return "General"; }

    virtual void input() {
        title = readText("Enter title: ");
        composer = readText("Enter composer: ");
        goal = readFloat("Enter goal hours (at least 0.1): ", 0.1);
        done = readFloat("Enter hours done: ", 0);
        level = readLevel();
    }

    virtual void output(ostream &out) const {
        out << id << "  " << typeName() << "  " << title << "  " << composer
            << "  Goal:" << goal << "  Done:" << done << "  Level:" << level;
    }

    FileRecord toRecord() const {
        FileRecord r = {};
        r.type = getType();
        r.id = id;
        strncpy(r.title, title.c_str(), MAX_TEXT - 1);
        strncpy(r.composer, composer.c_str(), MAX_TEXT - 1);
        r.goal = goal;
        r.done = done;
        r.level = level;
        r.extra = getExtra();
        return r;
    }

    operator float() const {
        return getPercent();
    }

    bool operator==(const Practice &p) const {
        return title == p.title && composer == p.composer;
    }

    bool operator<(const Practice &p) const {
        return getPercent() < p.getPercent();
    }

    Practice& operator+=(float hours) {
        done += hours;
        return *this;
    }

    friend ostream& operator<<(ostream &out, const Practice &p);
    friend istream& operator>>(istream &in, Practice &p);
    friend void showProgress(const Practice &p);

    static int getCount() { return count; }
    static void setCount(int n) { count = n; }
    static void addCount() { count++; }
    static void removeCount() { count--; }
};

int Practice::count = 0;

class PianoPractice : public Practice {
    int grade;
public:
    PianoPractice() : Practice() {
        grade = 1;
    }
    PianoPractice(int id, string title, string composer, float goal, float done, char level, int grade)
        : Practice(id, title, composer, goal, done, level) {
        this->grade = grade;
    }
    virtual int getType() const { return 1; }
    virtual int getExtra() const { return grade; }
    virtual string typeName() const { return "Piano"; }
    virtual void input() {
        Practice::input();
        grade = readInt("Enter piano grade (1-8): ", 1, 8);
    }
    virtual void output(ostream &out) const {
        Practice::output(out);
        out << "  Grade:" << grade;
    }
};

class GuitarPractice : public Practice {
    int capo;
public:
    GuitarPractice() : Practice() {
        capo = 0;
    }
    GuitarPractice(int id, string title, string composer, float goal, float done, char level, int capo)
        : Practice(id, title, composer, goal, done, level) {
        this->capo = capo;
    }
    virtual int getType() const { return 2; }
    virtual int getExtra() const { return capo; }
    virtual string typeName() const { return "Guitar"; }
    virtual void input() {
        Practice::input();
        capo = readInt("Enter capo fret (0-12): ", 0, 12);
    }
    virtual void output(ostream &out) const {
        Practice::output(out);
        out << "  Capo:" << capo;
    }
};

ostream& operator<<(ostream &out, const Practice &p) {
    p.output(out);
    return out;
}

istream& operator>>(istream &in, Practice &p) {
    p.input();
    return in;
}

void showProgress(const Practice &p) {
    float percent = p;
    cout << p.title << " - " << p.composer << endl;
    cout << "Goal: " << p.goal << "  Done: " << p.done << endl;
    cout << "Progress: " << percent << " %" << endl;
    if (percent >= 100)
        cout << "Goal completed!" << endl;
}

Practice* makeObject(const FileRecord &r) {
    if (r.type == 1)
        return new PianoPractice(r.id, r.title, r.composer, r.goal, r.done, r.level, r.extra);
    if (r.type == 2)
        return new GuitarPractice(r.id, r.title, r.composer, r.goal, r.done, r.level, r.extra);
    return new Practice(r.id, r.title, r.composer, r.goal, r.done, r.level);
}

int countRecords() {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin)
        return 0;
    fin.seekg(0, ios::end);
    int bytes = (int)fin.tellg();
    fin.close();
    return bytes / (int)sizeof(FileRecord);
}

FileRecord readRecord(int pos) {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin)
        throw MyError("Cannot open the data file.");
    FileRecord r = {};
    fin.seekg(pos * sizeof(FileRecord));
    fin.read((char*)&r, sizeof(r));
    fin.close();
    return r;
}

Practice* getRecord(int pos) {
    FileRecord r = readRecord(pos);
    return makeObject(r);
}

void writeRecordAt(int pos, const Practice *p) {
    FileRecord r = p->toRecord();
    fstream f(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!f)
        throw MyError("Cannot open the data file.");
    f.seekp(pos * sizeof(FileRecord));
    f.write((char*)&r, sizeof(r));
    f.close();
}

void appendRecord(const Practice *p) {
    FileRecord r = p->toRecord();
    ofstream fout(FILE_NAME, ios::binary | ios::app);
    if (!fout)
        throw MyError("Cannot open the data file.");
    fout.write((char*)&r, sizeof(r));
    fout.close();
}

int findPos(int id) {
    for (int i = 0; i < Practice::getCount(); i++) {
        FileRecord r = readRecord(i);
        if (r.id == id)
            return i;
    }
    return -1;
}

int askAndFind() {
    int id = readInt("Enter ID: ", 1, 999999);
    int pos = findPos(id);
    if (pos == -1)
        throw MyError("Piece not found.");
    return pos;
}

vector<Practice*> loadAll() {
    vector<Practice*> all;
    for (int i = 0; i < Practice::getCount(); i++)
        all.push_back(getRecord(i));
    return all;
}

void freeAll(vector<Practice*> &all) {
    int n = all.size();
    for (int i = 0; i < n; i++)
        delete all[i];
    all.clear();
}

string searchTitle;

bool hasTitle(Practice *p) {
    return p->getTitle() == searchTitle;
}

bool isCompleted(Practice *p) {
    return p->getPercent() >= 100;
}

bool higherProgress(Practice *a, Practice *b) {
    return *b < *a;
}

void addPiece() {
    if (Practice::getCount() >= MAX_RECORDS)
        throw MyError("Storage is full.");

    int id = readInt("Enter ID: ", 1, 999999);
    if (findPos(id) != -1)
        throw MyError("ID already exists.");

    cout << "1. Piano   2. Guitar   3. Other" << endl;
    int type = readInt("Choose instrument: ", 1, 3);

    Practice *p;
    if (type == 1)
        p = new PianoPractice();
    else if (type == 2)
        p = new GuitarPractice();
    else
        p = new Practice();

    p->setId(id);
    cin >> *p;

    vector<Practice*> all = loadAll();
    bool same = false;
    int n = all.size();
    for (int i = 0; i < n; i++) {
        if (*all[i] == *p)
            same = true;
    }
    freeAll(all);

    if (same) {
        delete p;
        throw MyError("This piece already exists.");
    }

    appendRecord(p);
    Practice::addCount();
    delete p;
    cout << "Piece added successfully." << endl;
}

void displayAll() {
    if (Practice::getCount() == 0)
        throw MyError("No records found.");
    vector<Practice*> all = loadAll();
    int n = all.size();
    for (int i = 0; i < n; i++)
        cout << *all[i] << endl;
    cout << "Total pieces: " << n << endl;
    freeAll(all);
}

void searchById() {
    int pos = askAndFind();
    Practice *p = getRecord(pos);
    cout << *p << endl;
    delete p;
}

void findByTitle() {
    searchTitle = readText("Enter title to find: ");
    vector<Practice*> all = loadAll();
    vector<Practice*>::iterator it = find_if(all.begin(), all.end(), hasTitle);
    if (it == all.end()) {
        freeAll(all);
        throw MyError("No piece with that title.");
    }
    cout << **it << endl;
    freeAll(all);
}

void progressPiece() {
    int pos = askAndFind();
    Practice *p = getRecord(pos);
    showProgress(*p);
    delete p;
}

void updateHours() {
    int pos = askAndFind();
    Practice *p = getRecord(pos);
    cout << "Current record: " << *p << endl;

    float newDone = readFloat("Enter new hours done: ", 0);
    if (!confirm("Save this change?")) {
        delete p;
        cout << "Update cancelled." << endl;
        return;
    }

    Practice oldCopy(*p);
    UndoItem item;
    item.id = oldCopy.getId();
    item.oldDone = oldCopy.getDone();
    undoStack.push(item);

    p->setDone(newDone);
    writeRecordAt(pos, p);
    delete p;
    cout << "Record updated." << endl;
}

void addHours() {
    int pos = askAndFind();
    Practice *p = getRecord(pos);
    float hours = readFloat("Hours practised today: ", 0.1);
    if (!confirm("Add these hours?")) {
        delete p;
        cout << "Cancelled." << endl;
        return;
    }

    UndoItem item;
    item.id = p->getId();
    item.oldDone = p->getDone();
    undoStack.push(item);

    *p += hours;
    writeRecordAt(pos, p);
    delete p;
    cout << "Hours added." << endl;
}

void undoHours() {
    if (undoStack.isEmpty())
        throw MyError("Nothing to undo.");
    UndoItem item = undoStack.pop();
    int pos = findPos(item.id);
    if (pos == -1)
        throw MyError("That piece no longer exists.");
    Practice *p = getRecord(pos);
    p->setDone(item.oldDone);
    writeRecordAt(pos, p);
    delete p;
    cout << "Last hours change undone." << endl;
}

void deletePiece() {
    int pos = askAndFind();
    Practice *p = getRecord(pos);
    cout << "Record to delete: " << *p << endl;
    delete p;

    if (!confirm("Are you sure you want to delete it?")) {
        cout << "Delete cancelled." << endl;
        return;
    }

    ifstream fin(FILE_NAME, ios::binary);
    ofstream fout(TEMP_NAME, ios::binary);
    FileRecord r;
    int i = 0;
    while (fin.read((char*)&r, sizeof(r))) {
        if (i != pos)
            fout.write((char*)&r, sizeof(r));
        i++;
    }
    fin.close();
    fout.close();

    remove(FILE_NAME);
    rename(TEMP_NAME, FILE_NAME);
    Practice::removeCount();
    cout << "Record deleted." << endl;
}

void comparePieces() {
    cout << "First piece - ";
    int pos1 = askAndFind();
    cout << "Second piece - ";
    int pos2 = askAndFind();

    Practice *a = getRecord(pos1);
    Practice *b = getRecord(pos2);

    if (*a == *b)
        cout << "Both are the same piece." << endl;

    if (*a < *b || *b < *a) {
        Practice best = biggerOf(*a, *b);
        cout << "Higher progress: " << best.getTitle() << endl;
    } else {
        cout << "Both have equal progress." << endl;
    }

    delete a;
    delete b;
}

void showSorted() {
    if (Practice::getCount() == 0)
        throw MyError("No records found.");
    vector<Practice*> all = loadAll();
    sort(all.begin(), all.end(), higherProgress);
    int n = all.size();
    for (int i = 0; i < n; i++)
        cout << all[i]->getPercent() << " %  " << *all[i] << endl;
    freeAll(all);
}

void countCompleted() {
    vector<Practice*> all = loadAll();
    int total = count_if(all.begin(), all.end(), isCompleted);
    cout << "Pieces with goal completed: " << total << endl;
    freeAll(all);
}

void exportCsv() {
    vector<Practice*> all = loadAll();
    ofstream fout(CSV_NAME);
    if (!fout) {
        freeAll(all);
        throw MyError("Cannot create the CSV file.");
    }
    fout << "ID,Instrument,Title,Composer,Goal,Done,Level,Extra" << endl;
    int n = all.size();
    for (int i = 0; i < n; i++) {
        Practice *p = all[i];
        fout << p->getId() << "," << p->typeName() << "," << p->getTitle() << ","
             << p->getComposer() << "," << p->getGoal() << "," << p->getDone() << ","
             << p->getLevel() << "," << p->getExtra() << endl;
    }
    fout.close();
    freeAll(all);
    cout << "Exported " << n << " records to " << CSV_NAME << endl;
}

int main() {
    Practice::setCount(countRecords());
    int choice = 0;

    while (choice != 14) {
        cout << "\n==== MUSIC PRACTICE TRACKER ====" << endl;
        cout << "1. Add new piece" << endl;
        cout << "2. Display all pieces" << endl;
        cout << "3. Search piece by ID" << endl;
        cout << "4. Find piece by title" << endl;
        cout << "5. Show practice progress" << endl;
        cout << "6. Update hours done" << endl;
        cout << "7. Add today's practice hours" << endl;
        cout << "8. Delete piece" << endl;
        cout << "9. Compare two pieces" << endl;
        cout << "10. Show pieces sorted by progress" << endl;
        cout << "11. Count completed pieces" << endl;
        cout << "12. Export to CSV" << endl;
        cout << "13. Undo last hours change" << endl;
        cout << "14. Exit" << endl;
        choice = readInt("Enter your choice: ", 1, 14);

        try {
            switch (choice) {
                case 1: addPiece(); break;
                case 2: displayAll(); break;
                case 3: searchById(); break;
                case 4: findByTitle(); break;
                case 5: progressPiece(); break;
                case 6: updateHours(); break;
                case 7: addHours(); break;
                case 8: deletePiece(); break;
                case 9: comparePieces(); break;
                case 10: showSorted(); break;
                case 11: countCompleted(); break;
                case 12: exportCsv(); break;
                case 13: undoHours(); break;
                case 14: cout << "Goodbye!" << endl; break;
            }
        } catch (MyError &e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}