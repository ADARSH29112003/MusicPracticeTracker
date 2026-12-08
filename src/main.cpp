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