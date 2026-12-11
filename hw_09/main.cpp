#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <utility>

class Group;

class StudentCard {
private:
    unsigned card_id;
    std::string faculty;

public:
    StudentCard() : card_id(0), faculty("") {}
    StudentCard(unsigned id, const std::string& f) : card_id(id), faculty(f) {}
    StudentCard& operator=(const StudentCard& o) {
        card_id = o.card_id;
        faculty = o.faculty;
        return *this;
    }
    unsigned get_id() const { return card_id; }
    std::string get_faculty() const { return faculty; }
};

class Groupmate {
private:
    static unsigned count;
    static unsigned nextId;
    static const std::string class_name;

    const unsigned id;
    std::string firstName;
    std::string lastName;
    int age;
    int* marks;
    int marksCount;

    StudentCard card;
    Group* group;

    void normalize();

    friend void set_group(Groupmate&, Group*);
    friend class Group;

public:
    Groupmate();
    Groupmate(const std::string& fn, const std::string& ln, int a, const int* m, int cnt);
    Groupmate(const Groupmate& other);
    Groupmate(Groupmate&& other) noexcept;
    Groupmate& operator=(const Groupmate& other);
    Groupmate& operator=(Groupmate&& other) noexcept;
    ~Groupmate();

    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    int getAge() const { return age; }
    int getMarksCount() const { return marksCount; }
    int getMark(int i) const {
        if (i < 0 || i >= marksCount) throw std::out_of_range("index out of range");
        return marks[i];
    }
    unsigned getId() const { return id; }

    void setFirstName(const std::string& fn) { firstName = fn; normalize(); }
    void setLastName(const std::string& ln) { lastName = ln; normalize(); }
    void setAge(int a) { age = a; normalize(); }

    void setCard(const StudentCard& c) { card = c; }
    const StudentCard& getCard() const { return card; }

    Group* getGroup() const { return group; }

    static unsigned getCount() { return count; }
    static void printCount() { std::cout << "Total " << class_name << ": " << count << std::endl; }

    bool operator<(const Groupmate& o) const { return id < o.id; }

    friend std::ostream& operator<<(std::ostream&, const Groupmate&);
    friend std::istream& operator>>(std::istream&, Groupmate&);
};

unsigned Groupmate::count = 0;
unsigned Groupmate::nextId = 1;
const std::string Groupmate::class_name = "Groupmate";

class Group {
private:
    std::string name;

public:
    Group(const std::string& n) : name(n) {}
    std::string getName() const { return name; }
    void changeAge(Groupmate& g, int newAge) { g.age = newAge; g.normalize(); }
    void changeGroup(Groupmate& g, Group* grp) { g.group = grp; }
};

void set_group(Groupmate& g, Group* grp) { g.group = grp; }

void Groupmate::normalize() {
    if (firstName.empty()) throw std::invalid_argument("first name is empty");
    if (lastName.empty()) throw std::invalid_argument("last name is empty");
    if (age < 16 || age > 100) throw std::out_of_range("age out of [16,100]");
    for (int i = 0; i < marksCount; ++i)
        if (marks[i] < 2 || marks[i] > 5) throw std::out_of_range("mark out of [2,5]");

    std::string* fields[2] = { &firstName, &lastName };
    for (int f = 0; f < 2; ++f) {
        std::string& s = *fields[f];
        if (!s.empty()) {
            s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
            for (std::size_t i = 1; i < s.size(); ++i)
                s[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i])));
        }
    }
}

Groupmate::Groupmate()
    : id(nextId++), firstName("Ivan"), lastName("Ivanov"), age(18),
      marksCount(0), marks(nullptr), card(), group(nullptr) {
    ++count;
}

Groupmate::Groupmate(const std::string& fn, const std::string& ln, int a, const int* m, int cnt)
    : id(nextId++), firstName(fn), lastName(ln), age(a),
      marksCount(cnt), marks(nullptr), card(), group(nullptr) {
    if (cnt > 0) {
        marks = new int[cnt];
        for (int i = 0; i < cnt; ++i) marks[i] = m[i];
    }
    ++count;
    try { normalize(); }
    catch (...) { --count; delete[] marks; throw; }
}

Groupmate::Groupmate(const Groupmate& o)
    : id(nextId++), firstName(o.firstName), lastName(o.lastName), age(o.age),
      marksCount(o.marksCount), marks(nullptr), card(o.card), group(o.group) {
    if (marksCount > 0) {
        marks = new int[marksCount];
        for (int i = 0; i < marksCount; ++i) marks[i] = o.marks[i];
    }
    ++count;
}

Groupmate::Groupmate(Groupmate&& o) noexcept
    : id(nextId++), firstName(std::move(o.firstName)), lastName(std::move(o.lastName)),
      age(o.age), marks(o.marks), marksCount(o.marksCount),
      card(o.card), group(o.group) {
    o.marks = nullptr;
    o.marksCount = 0;
    o.age = 0;
    o.group = nullptr;
    ++count;
}

Groupmate& Groupmate::operator=(const Groupmate& o) {
    if (this == &o) return *this;
    firstName = o.firstName;
    lastName = o.lastName;
    age = o.age;
    delete[] marks;
    marksCount = o.marksCount;
    marks = nullptr;
    if (marksCount > 0) {
        marks = new int[marksCount];
        for (int i = 0; i < marksCount; ++i) marks[i] = o.marks[i];
    }
    card = o.card;
    group = o.group;
    return *this;
}

Groupmate& Groupmate::operator=(Groupmate&& o) noexcept {
    if (this == &o) return *this;
    delete[] marks;
    firstName = std::move(o.firstName);
    lastName = std::move(o.lastName);
    age = o.age;
    marks = o.marks;
    marksCount = o.marksCount;
    card = o.card;
    group = o.group;
    o.marks = nullptr;
    o.marksCount = 0;
    o.age = 0;
    o.group = nullptr;
    return *this;
}

Groupmate::~Groupmate() {
    --count;
    delete[] marks;
}

std::ostream& operator<<(std::ostream& os, const Groupmate& g) {
    os << "Groupmate{id=" << g.id << ", class=" << Groupmate::class_name
       << ", count=" << Groupmate::count
       << ", name=\"" << g.firstName << " " << g.lastName << "\""
       << ", age=" << g.age << ", marks=[";
    for (int i = 0; i < g.marksCount; ++i) {
        if (i) os << ", ";
        os << g.marks[i];
    }
    os << "], card=" << g.card.get_id()
       << ", group=" << (g.group ? g.group->getName() : "none") << "}";
    return os;
}

std::istream& operator>>(std::istream& is, Groupmate& g) {
    std::string fn, ln; int a, n;
    is >> fn >> ln >> a >> n;
    if (!is) return is;
    int* m = nullptr;
    if (n > 0) {
        m = new int[n];
        for (int i = 0; i < n; ++i) is >> m[i];
        if (!is) { delete[] m; return is; }
    }
    try {
        g.setFirstName(fn);
        g.setLastName(ln);
        g.setAge(a);
        delete[] g.marks;
        g.marks = m;
        g.marksCount = n;
        g.normalize();
    } catch (...) { delete[] m; throw; }
    return is;
}

int main() {
    int m1[] = {4, 5, 3};
    Groupmate a("ivan", "petrov", 20, m1, 3);
    Group grp("CS-101");
    set_group(a, &grp);
    a.setCard(StudentCard(42, "FIT"));

    Groupmate b = a;
    Groupmate c = std::move(b);

    grp.changeAge(c, 25);
    grp.changeGroup(c, &grp);

    std::cout << a << std::endl;
    std::cout << c << std::endl;

    return 0;
}