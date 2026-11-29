#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>   // remove(), rename()
#include <cctype>   // toupper()
using namespace std;

const char FILE_NAME[] = "practice.dat";
const char TEMP_NAME[] = "temp.dat";
const int MAX_RECORDS = 50;

// ---------- Plain data stored in the file (no virtual functions here) ----------
struct FileRecord {
    int type;          // 0 = General, 1 = Piano, 2 = Guitar
    int id;
    char title[30];
    char composer[30];
    float goal;
    float done;
    char level;
    int extra;         // piano grade OR guitar capo
};

// ---------- Small input helpers (they keep asking until input is valid) ----------
int readInt(const char *msg, int low, int high) {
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

float readFloat(const char *msg, float low) {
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

void readText(const char *msg, char dest[], int size) {
    while (true) {
        cout << msg;
        cin.getline(dest, size);
        if (cin.fail()) {               // text was too long
            cin.clear();
            cin.ignore(1000, '\n');
        }
        if (strlen(dest) > 0) return;   // must not be empty
        cout << "Cannot be empty. ";
    }
}

char readLevel() {
    char l;
    while (true) {
        cout << "Enter level (B/I/A): ";
        cin >> l;
        cin.ignore(1000, '\n');
        l = toupper(l);
        if (l == 'B' || l == 'I' || l == 'A') return l;
        cout << "Invalid. ";
    }
}

bool confirm(const char *msg) {
    char c;
    cout << msg << " (y/n): ";
    cin >> c;
    cin.ignore(1000, '\n');
    return (c == 'y' || c == 'Y');
}

// ======================= BASE CLASS =======================
class Practice {
protected:                  // protected: child classes can use these too
    int id;
    char title[30];
    char composer[30];
    float goal;
    float done;
    char level;
    static int cnt;         // shared by all objects: how many records exist

public:
    // Default constructor
    Practice() {
        id = 0;
        strcpy(title, "");
        strcpy(composer, "");
        goal = 0;
        done = 0;
        level = 'B';
    }

    // Constructor that builds an object from a record read from the file
    Practice(const FileRecord &r) {
        id = r.id;
        strcpy(title, r.title);
        strcpy(composer, r.composer);
        goal = r.goal;
        done = r.done;
        level = r.level;
    }

    // Copy constructor
    Practice(const Practice &p) {
        id = p.id;
        strcpy(title, p.title);
        strcpy(composer, p.composer);
        goal = p.goal;
        done = p.done;
        level = p.level;
    }

    // Virtual destructor: when we delete a Practice* that really points to a
    // PianoPractice, C++ cleans up the correct (child) class too.
    virtual ~Practice() {
    }

    int getId() const { return id; }
    void setId(int i) { id = i; }
    void setDone(float d) { done = d; }

    float getPercent() const {
        if (goal <= 0) return 0;
        return done / goal * 100;
    }

    // ----- virtual functions: each child class can give its own version -----
    virtual int getType() const { return 0; }
    virtual int getExtra() const { return 0; }
    virtual const char* typeName() const { return "General"; }

    virtual void input() {
        readText("Enter title: ", title, 30);
        readText("Enter composer: ", composer, 30);
        goal  = readFloat("Enter goal hours (at least 0.1): ", 0.1);
        done  = readFloat("Enter hours done: ", 0);
        level = readLevel();
    }

    virtual void output(ostream &out) const {
        out << id << "  " << typeName() << "  " << title << "  " << composer
            << "  Goal:" << goal << "  Done:" << done << "  Level:" << level;
    }

    // Convert the object into a plain record so it can be saved in the file
    FileRecord toRecord() const {
        FileRecord r = {};
        r.type = getType();
        r.id = id;
        strcpy(r.title, title);
        strcpy(r.composer, composer);
        r.goal = goal;
        r.done = done;
        r.level = level;
        r.extra = getExtra();
        return r;
    }

    // ----- operator overloading -----
    // Type conversion: a Practice can be used as a float (its progress %)
    operator float() const { return getPercent(); }

    // == : same piece if title and composer are the same
    bool operator==(const Practice &p) const {
        return strcmp(title, p.title) == 0 && strcmp(composer, p.composer) == 0;
    }

    // < : a piece is "less" if its progress is lower
    bool operator<(const Practice &p) const {
        return getPercent() < p.getPercent();
    }

    // += : add practice hours   (example: piece += 2.5;)
    Practice& operator+=(float hours) {
        done += hours;
        return *this;
    }

    // << and >> are friends so they can be used like cout << p and cin >> p
    friend ostream& operator<<(ostream &out, const Practice &p);
    friend istream& operator>>(istream &in, Practice &p);
    friend void showProgress(const Practice &p);

    // static functions
    static int getCount() { return cnt; }
    static void addCount() { cnt++; }
    static void removeCount() { cnt--; }
};

int Practice::cnt = 0;

// ======================= DERIVED CLASS 1 =======================
class PianoPractice : public Practice {
    int grade;      // 1 to 8
public:
    PianoPractice() : Practice() { grade = 1; }
    PianoPractice(const FileRecord &r) : Practice(r) { grade = r.extra; }

    virtual int getType() const { return 1; }
    virtual int getExtra() const { return grade; }
    virtual const char* typeName() const { return "Piano"; }

    virtual void input() {
        Practice::input();                    // first read the common data
        grade = readInt("Enter piano grade (1-8): ", 1, 8);
    }
    virtual void output(ostream &out) const {
        Practice::output(out);                // first print the common data
        out << "  Grade:" << grade;
    }
};

// ======================= DERIVED CLASS 2 =======================
class GuitarPractice : public Practice {
    int capo;       // 0 to 12
public:
    GuitarPractice() : Practice() { capo = 0; }
    GuitarPractice(const FileRecord &r) : Practice(r) { capo = r.extra; }

    virtual int getType() const { return 2; }
    virtual int getExtra() const { return capo; }
    virtual const char* typeName() const { return "Guitar"; }

    virtual void input() {
        Practice::input();
        capo = readInt("Enter capo fret (0-12): ", 0, 12);
    }
    virtual void output(ostream &out) const {
        Practice::output(out);
        out << "  Capo:" << capo;
    }
};

// ---------- << and >> just call the virtual functions ----------
ostream& operator<<(ostream &out, const Practice &p) {
    p.output(out);
    return out;
}

istream& operator>>(istream &in, Practice &p) {
    p.input();
    return in;
}

// Friend function: can read private/protected data of Practice
void showProgress(const Practice &p) {
    float percent = p;     // type conversion: Practice -> float
    cout << p.title << " - " << p.composer << endl;
    cout << "Goal: " << p.goal << "  Done: " << p.done << endl;
    cout << "Progress: " << percent << " %" << endl;
    if (percent >= 100)
        cout << "Goal completed!" << endl;
}

// ======================= FILE FUNCTIONS =======================

// Look at the "type" in the record and create the right kind of object with new
Practice* makeObject(const FileRecord &r) {
    if (r.type == 1) return new PianoPractice(r);
    if (r.type == 2) return new GuitarPractice(r);
    return new Practice(r);
}

void loadCount() {
    ifstream fin(FILE_NAME, ios::binary);
    FileRecord r;
    while (fin.read((char*)&r, sizeof(r))) {
        Practice::addCount();
    }
    fin.close();
}

// Returns a NEW object. The caller must delete it.
Practice* getRecord(int pos) {
    ifstream fin(FILE_NAME, ios::binary);
    FileRecord r = {};
    fin.seekg(pos * sizeof(FileRecord));
    fin.read((char*)&r, sizeof(r));
    fin.close();
    return makeObject(r);
}

void saveAt(int pos, const Practice *p) {
    FileRecord r = p->toRecord();
    fstream f(FILE_NAME, ios::binary | ios::in | ios::out);
    f.seekp(pos * sizeof(FileRecord));
    f.write((char*)&r, sizeof(r));
    f.close();
}

int findPos(int id) {
    for (int i = 0; i < Practice::getCount(); i++) {
        Practice *p = getRecord(i);
        int found = p->getId();
        delete p;
        if (found == id) return i;
    }
    return -1;
}

int readId() {
    return readInt("Enter ID: ", 1, 999999);
}

// ======================= MENU FUNCTIONS =======================

void addPiece() {
    if (Practice::getCount() >= MAX_RECORDS) {
        cout << "Storage is full." << endl;
        return;
    }

    int id = readId();
    if (findPos(id) != -1) {
        cout << "ID already exists." << endl;
        return;
    }

    cout << "1. Piano   2. Guitar   3. Other" << endl;
    int type = readInt("Choose instrument: ", 1, 3);

    Practice *p;                          // a base pointer can point to any child
    if (type == 1)      p = new PianoPractice();
    else if (type == 2) p = new GuitarPractice();
    else                p = new Practice();

    p->setId(id);
    cin >> *p;                            // uses overloaded >>

    // check for the same title + composer using overloaded ==
    for (int i = 0; i < Practice::getCount(); i++) {
        Practice *old = getRecord(i);
        bool same = (*old == *p);
        delete old;
        if (same) {
            cout << "This piece already exists." << endl;
            delete p;
            return;
        }
    }

    FileRecord r = p->toRecord();
    ofstream fout(FILE_NAME, ios::binary | ios::app);
    fout.write((char*)&r, sizeof(r));
    fout.close();

    Practice::addCount();
    delete p;
    cout << "Piece added successfully." << endl;
}

void displayAll() {
    if (Practice::getCount() == 0) {
        cout << "No records found." << endl;
        return;
    }
    for (int i = 0; i < Practice::getCount(); i++) {
        Practice *p = getRecord(i);
        cout << *p << endl;               // uses overloaded <<
        delete p;
    }
    cout << "Total pieces: " << Practice::getCount() << endl;
}

void searchPiece() {
    int pos = findPos(readId());
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }
    Practice *p = getRecord(pos);
    cout << *p << endl;
    delete p;
}

void progressPiece() {
    int pos = findPos(readId());
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }
    Practice *p = getRecord(pos);
    showProgress(*p);
    delete p;
}

// Replace "hours done" with a new value (with confirmation)
void updateHours() {
    int pos = findPos(readId());
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }
    Practice *p = getRecord(pos);
    cout << "Current record: " << *p << endl;

    float newDone = readFloat("Enter new hours done: ", 0);
    if (confirm("Save this change?")) {
        p->setDone(newDone);
        saveAt(pos, p);
        cout << "Record updated." << endl;
    } else {
        cout << "Update cancelled." << endl;
    }
    delete p;
}

// Add today's hours to the old value, using overloaded +=
void addHours() {
    int pos = findPos(readId());
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }
    Practice *p = getRecord(pos);
    float hrs = readFloat("Hours practised today: ", 0.1);
    if (confirm("Add these hours?")) {
        *p += hrs;                        // uses overloaded +=
        saveAt(pos, p);
        cout << "Hours added." << endl;
    } else {
        cout << "Cancelled." << endl;
    }
    delete p;
}

void deletePiece() {
    int pos = findPos(readId());
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }
    Practice *p = getRecord(pos);
    cout << "Record to delete: " << *p << endl;
    delete p;

    if (!confirm("Are you sure you want to delete it?")) {
        cout << "Delete cancelled." << endl;
        return;
    }

    // copy every record except the one to delete into a temp file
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
    int pos1 = findPos(readId());
    cout << "Second piece - ";
    int pos2 = findPos(readId());
    if (pos1 == -1 || pos2 == -1) {
        cout << "One or both pieces not found." << endl;
        return;
    }
    Practice *a = getRecord(pos1);
    Practice *b = getRecord(pos2);

    if (*a == *b)
        cout << "Both are the same piece." << endl;
    if (*a < *b)
        cout << "Second piece has more progress." << endl;
    else if (*b < *a)
        cout << "First piece has more progress." << endl;
    else
        cout << "Both have equal progress." << endl;

    delete a;
    delete b;
}

int main() {
    int choice;
    loadCount();

    do {
        cout << "\n==== MUSIC PRACTICE TRACKER ====" << endl;
        cout << "1. Add new piece" << endl;
        cout << "2. Display all pieces" << endl;
        cout << "3. Search piece by ID" << endl;
        cout << "4. Show practice progress" << endl;
        cout << "5. Update hours done" << endl;
        cout << "6. Add today's practice hours" << endl;
        cout << "7. Delete piece" << endl;
        cout << "8. Compare two pieces" << endl;
        cout << "9. Exit" << endl;
        choice = readInt("Enter your choice: ", 1, 9);

        switch (choice) {
            case 1: addPiece(); break;
            case 2: displayAll(); break;
            case 3: searchPiece(); break;
            case 4: progressPiece(); break;
            case 5: updateHours(); break;
            case 6: addHours(); break;
            case 7: deletePiece(); break;
            case 8: comparePieces(); break;
            case 9: cout << "Goodbye!" << endl; break;
        }
    } while (choice != 9);

    return 0;
}