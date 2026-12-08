#include <iostream>
#include <fstream>
using namespace std;

struct Err { string m; };

template <class T> T bigger(T a, T b) { return a < b ? b : a; }

template <class T> class Stack {
    T v[20];
    int top;
public:
    Stack() : top(0) {}
    bool empty() const { return top == 0; }
    void push(T x) { if (top < 20) v[top++] = x; }
    T pop() { return v[--top]; }
};

string text(string m) {
    string s;
    do { cout << m; getline(cin, s); } while (s.empty() && cout << "Cannot be empty.\n");
    return s;
}

float num(string m, float lo, float hi = 1e9) {
    float n;
    cout << m;
    while (!(cin >> n) || n < lo || n > hi) {
        cin.clear(); cin.ignore(1000, '\n');
        cout << "Invalid. " << m;
    }
    cin.ignore(1000, '\n');
    return n;
}

bool confirm(string m) { return text(m + " (y/n): ")[0] == 'y'; }

class Practice {
protected:
    int id, ex;
    string title, comp;
    float goal, done;
    char lvl;
    static int count;
public:
    Practice(int i = 0) : id(i), ex(0), goal(0), done(0), lvl('B') {}
    virtual ~Practice() {}
    virtual int type() const { return 0; }
    virtual string name() const { return "General"; }
    virtual void input() {
        title = text("Title: ");
        comp = text("Composer: ");
        goal = num("Goal hours (min 0.1): ", 0.1);
        done = num("Hours done: ", 0);
        do lvl = text("Level (B/I/A): ")[0] & ~32; while (lvl != 'B' && lvl != 'I' && lvl != 'A');
    }
    virtual void output(ostream &o) const {
        o << id << " " << name() << " " << title << " " << comp << " Goal:" << goal
          << " Done:" << done << " Level:" << lvl;
        if (ex) o << " Extra:" << ex;
    }
    void save(ostream &f) const {
        f << type() << ' ' << id << '\n' << title << '\n' << comp << '\n'
          << goal << ' ' << done << ' ' << lvl << ' ' << ex << '\n';
    }
    void load(istream &f) {
        f.ignore(1000, '\n');
        getline(f, title); getline(f, comp);
        f >> goal >> done >> lvl >> ex;
    }
    int getId() const { return id; }
    float getDone() const { return done; }
    void setDone(float d) { done = d; }
    float percent() const { return goal > 0 ? done / goal * 100 : 0; }

    operator float() const { return percent(); }
    bool operator==(const Practice &p) const { return title == p.title && comp == p.comp; }
    bool operator<(const Practice &p) const { return percent() < p.percent(); }
    Practice& operator+=(float h) { done += h; return *this; }

    friend ostream& operator<<(ostream &o, const Practice &p) { p.output(o); return o; }
    friend istream& operator>>(istream &i, Practice &p) { p.input(); return i; }
    friend void showProgress(const Practice &p) {
        cout << p.title << " - " << p.comp << "\nGoal: " << p.goal << "  Done: " << p.done
             << "\nProgress: " << (float)p << " %\n";
        if (p.percent() >= 100) cout << "Goal completed!\n";
    }
    friend bool sameTitle(const Practice &p, const string &t) { return p.title == t; }
    static int getCount() { return count; }
    static void setCount(int n) { count = n; }
};
int Practice::count = 0;

class PianoPractice : public Practice {
public:
    PianoPractice(int i = 0) : Practice(i) {}
    int type() const { return 1; }
    string name() const { return "Piano"; }
};

int main() {
    Practice* list[50];
    int n = 0, nextId = 1;
    Stack<int> undo;                       // last added ids (undo ke liye)

    // ---------- File se load ----------
    ifstream in("practice.txt");
    if (in) {
        int t, id;
        while (n < 50 && in >> t >> id) {
            Practice* p = (t == 1) ? new PianoPractice(id) : new Practice(id);
            p->load(in);
            list[n++] = p;
            if (id >= nextId) nextId = id + 1;
        }
    }
    Practice::setCount(n);

    // ---------- ID se index dhundhne ka helper ----------
    auto find = [&](int id) -> int {
        for (int i = 0; i < n; i++)
            if (list[i]->getId() == id) return i;
        throw Err{"Practice with that ID not found."};
    };

    int ch;
    do {
        cout << "\n===== PRACTICE TRACKER =====\n"
             << "1. Add practice\n"
             << "2. Show all\n"
             << "3. Log hours\n"
             << "4. Show progress\n"
             << "5. Search by title\n"
             << "6. Compare two practices\n"
             << "7. Undo last add\n"
             << "0. Save & Exit\n";
        ch = (int)num("Choice: ", 0, 7);

        try {
            switch (ch) {
            case 1: {
                if (n >= 50) throw Err{"List is full."};
                Practice* p;
                if (confirm("Piano practice?")) p = new PianoPractice(nextId);
                else p = new Practice(nextId);
                cin >> *p;                          // operator>>
                for (int i = 0; i < n; i++)         // operator==
                    if (*list[i] == *p) {
                        delete p;
                        throw Err{"Same title and composer already exist."};
                    }
                list[n++] = p;
                undo.push(nextId++);
                Practice::setCount(n);
                cout << "Added!\n";
                break;
            }
            case 2:
                if (n == 0) cout << "Nothing to show.\n";
                for (int i = 0; i < n; i++)
                    cout << *list[i] << endl;       // operator<<
                cout << "Total: " << Practice::getCount() << endl;
                break;
            case 3: {
                int i = find((int)num("ID: ", 1));
                float h = num("Hours to add: ", 0.1);
                *list[i] += h;                      // operator+=
                cout << "Updated. Total done: " << list[i]->getDone() << endl;
                break;
            }
            case 4: {
                int i = find((int)num("ID: ", 1));
                showProgress(*list[i]);             // friend function
                break;
            }
            case 5: {
                string t = text("Title to search: ");
                bool found = false;
                for (int i = 0; i < n; i++)
                    if (sameTitle(*list[i], t)) {   // friend function
                        cout << *list[i] << endl;
                        found = true;
                    }
                if (!found) cout << "No match.\n";
                break;
            }
            case 6: {
                int a = find((int)num("First ID: ", 1));
                int b = find((int)num("Second ID: ", 1));
                Practice best = bigger(*list[a], *list[b]);   // template + operator<
                cout << "Ahead in progress:\n";
                showProgress(best);
                break;
            }
            case 7: {
                if (undo.empty()) throw Err{"Nothing to undo."};
                int i = find(undo.pop());
                delete list[i];
                for (int j = i; j < n - 1; j++) list[j] = list[j + 1];
                n--;
                Practice::setCount(n);
                cout << "Last add undone.\n";
                break;
            }
            }
        } catch (Err &e) {
            cout << "Error: " << e.m << endl;
        }
    } while (ch != 0);

    // ---------- File me save ----------
    ofstream out("practice.txt");
    for (int i = 0; i < n; i++) list[i]->save(out);

    for (int i = 0; i < n; i++) delete list[i];
    cout << "Saved. Bye!\n";
    return 0;
}