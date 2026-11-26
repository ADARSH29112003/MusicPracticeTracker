#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Practice {
    int id;
    char title[30];
    char composer[30];
    float goal;
    float done;
    char level;
    static int cnt;

public:
    Practice() {
        id = 0;
        strcpy(title, "");
        strcpy(composer, "");
        goal = 0;
        done = 0;
        level = 'B';
    }

    Practice(int i, char t[], char c[], float g, float d, char l) {
        id = i;
        strcpy(title, t);
        strcpy(composer, c);
        goal = g;
        done = d;
        level = l;
    }

    Practice(const Practice &p) {
        id = p.id;
        strcpy(title, p.title);
        strcpy(composer, p.composer);
        goal = p.goal;
        done = p.done;
        level = p.level;
    }

    ~Practice() {
    }

    int getId() {
        return id;
    }

    void setDone(float d) {
        done = d;
    }

    void show() {
        cout << id << "  " << title << "  " << composer << "  "
             << goal << "  " << done << "  " << level << endl;
    }

    static int getCount() {
        return cnt;
    }

    static void addCount() {
        cnt++;
    }

    friend void showProgress(Practice &p);
};

int Practice::cnt = 0;

void showProgress(Practice &p) {
    float percent = p.done / p.goal * 100;
    cout << p.title << " - " << p.composer << endl;
    cout << "Goal: " << p.goal << "  Done: " << p.done << endl;
    cout << "Progress: " << percent << " %" << endl;
    if (percent >= 100)
        cout << "Goal completed!" << endl;
}

void loadCount() {
    ifstream fin("practice.dat", ios::binary);
    Practice p;
    while (fin.read((char*)&p, sizeof(p))) {
        Practice::addCount();
    }
    fin.close();
}

Practice getRecord(int pos) {
    ifstream fin("practice.dat", ios::binary);
    Practice p;
    fin.seekg(pos * sizeof(Practice));
    fin.read((char*)&p, sizeof(p));
    fin.close();
    return p;
}

int findPos(int id) {
    for (int i = 0; i < Practice::getCount(); i++) {
        Practice p = getRecord(i);
        if (p.getId() == id)
            return i;
    }
    return -1;
}

int readId() {
    int id;
    cout << "Enter ID: ";
    cin >> id;
    while (cin.fail() || id <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid ID. Enter again: ";
        cin >> id;
    }
    return id;
}

void addPiece() {
    if (Practice::getCount() == 50) {
        cout << "Storage is full." << endl;
        return;
    }

    int id = readId();

    int flag = 0;
    if (findPos(id) != -1)
        flag = 1;
    if (flag == 1) {
        cout << "ID already exists." << endl;
        return;
    }

    char title[30], composer[30];
    float goal, done;
    char level;

    cin.ignore(1000, '\n');
    cout << "Enter title: ";
    cin.getline(title, 30);
    cout << "Enter composer: ";
    cin.getline(composer, 30);

    cout << "Enter goal hours: ";
    cin >> goal;
    while (cin.fail() || goal <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. Enter again: ";
        cin >> goal;
    }

    cout << "Enter hours done: ";
    cin >> done;
    while (cin.fail() || done < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. Enter again: ";
        cin >> done;
    }

    cout << "Enter level (B/I/A): ";
    cin >> level;
    while (level != 'B' && level != 'I' && level != 'A') {
        cout << "Invalid. Enter B, I or A: ";
        cin >> level;
    }

    Practice p(id, title, composer, goal, done, level);

    ofstream fout("practice.dat", ios::binary | ios::app);
    fout.write((char*)&p, sizeof(p));
    fout.close();

    Practice::addCount();
    cout << "Piece added successfully." << endl;
}

void displayAll() {
    if (Practice::getCount() == 0) {
        cout << "No records found." << endl;
        return;
    }
    for (int i = 0; i < Practice::getCount(); i++) {
        Practice p = getRecord(i);
        p.show();
    }
    cout << "Total pieces: " << Practice::getCount() << endl;
}

void searchPiece() {
    int id = readId();
    int pos = findPos(id);
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }
    Practice p = getRecord(pos);
    p.show();
}

void progressPiece() {
    int id = readId();
    int pos = findPos(id);
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }
    Practice p = getRecord(pos);
    showProgress(p);
}

void updateHours() {
    int id = readId();
    int pos = findPos(id);
    if (pos == -1) {
        cout << "Piece not found." << endl;
        return;
    }

    Practice p = getRecord(pos);

    float newDone;
    cout << "Enter new hours done: ";
    cin >> newDone;
    while (cin.fail() || newDone < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. Enter again: ";
        cin >> newDone;
    }
    p.setDone(newDone);

    fstream f("practice.dat", ios::binary | ios::in | ios::out);
    f.seekp(pos * sizeof(Practice));
    f.write((char*)&p, sizeof(p));
    f.close();

    cout << "Record updated." << endl;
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
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: addPiece(); break;
            case 2: displayAll(); break;
            case 3: searchPiece(); break;
            case 4: progressPiece(); break;
            case 5: updateHours(); break;
            case 6: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    } while (choice != 6);

    return 0;
}