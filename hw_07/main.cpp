#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <vector>
#include <list>
#include <set>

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

    void normalize();

public:
    Groupmate();
    Groupmate(const std::string& fn, const std::string& ln, int a, const int* m, int cnt);
    Groupmate(const Groupmate& other);
    Groupmate& operator=(const Groupmate& other);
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

    static unsigned getCount() { return count; }
    static void printCount() { std::cout << "Total " << class_name << ": " << count << std::endl; }

    bool operator<(const Groupmate& o) const { return id < o.id; }

    friend std::ostream& operator<<(std::ostream&, const Groupmate&);
    friend std::istream& operator>>(std::istream&, Groupmate&);
};

unsigned Groupmate::count = 0;
unsigned Groupmate::nextId = 1;
const std::string Groupmate::class_name = "Groupmate";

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
    : id(nextId++), firstName("Ivan"), lastName("Ivanov"), age(18), marksCount(0), marks(nullptr) {
    ++count;
    std::cout << "[Groupmate] default ctor | id=" << id << " | count=" << count << std::endl;
}

Groupmate::Groupmate(const std::string& fn, const std::string& ln, int a, const int* m, int cnt)
    : id(nextId++), firstName(fn), lastName(ln), age(a), marksCount(cnt), marks(nullptr) {
    if (cnt > 0) {
        marks = new int[cnt];
        for (int i = 0; i < cnt; ++i) marks[i] = m[i];
    }
    ++count;
    std::cout << "[Groupmate] init ctor | id=" << id << " | count=" << count << std::endl;
    try { normalize(); }
    catch (...) { --count; delete[] marks; throw; }
}

Groupmate::Groupmate(const Groupmate& o)
    : id(nextId++), firstName(o.firstName), lastName(o.lastName), age(o.age), marksCount(o.marksCount), marks(nullptr) {
    if (marksCount > 0) {
        marks = new int[marksCount];
        for (int i = 0; i < marksCount; ++i) marks[i] = o.marks[i];
    }
    ++count;
    std::cout << "[Groupmate] copy ctor | id=" << id << " | count=" << count << std::endl;
}

Groupmate& Groupmate::operator=(const Groupmate& o) {
    std::cout << "[Groupmate] operator= | id=" << id << " | count=" << count << std::endl;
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
    return *this;
}

Groupmate::~Groupmate() {
    --count;
    delete[] marks;
    std::cout << "[Groupmate] dtor | id=" << id << " | count=" << count << std::endl;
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
    os << "]}";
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

template <typename T>
class GroupmateT {
private:
    static unsigned count;
    static unsigned nextId;
    static const std::string class_name;

    const unsigned id;
    std::string firstName;
    std::string lastName;
    int age;
    T* marks;
    int marksCount;

    void normalize();

public:
    GroupmateT();
    GroupmateT(const std::string& fn, const std::string& ln, int a, const T* m, int cnt);
    GroupmateT(const GroupmateT& other);
    GroupmateT& operator=(const GroupmateT& other);
    ~GroupmateT();

    std::string getFirstName() const;
    std::string getLastName() const;
    int getAge() const;
    int getMarksCount() const;
    T getMark(int i) const;
    unsigned getId() const;

    static unsigned getCount();
    static void printCount();
};

template <typename T>
unsigned GroupmateT<T>::count = 0;

template <typename T>
unsigned GroupmateT<T>::nextId = 1;

template <typename T>
const std::string GroupmateT<T>::class_name = "GroupmateT";

template <typename T>
void GroupmateT<T>::normalize() {
    if (firstName.empty()) throw std::invalid_argument("first name is empty");
    if (lastName.empty()) throw std::invalid_argument("last name is empty");
    if (age < 16 || age > 100) throw std::out_of_range("age out of [16,100]");
    for (int i = 0; i < marksCount; ++i)
        if (marks[i] < T(2) || marks[i] > T(5)) throw std::out_of_range("mark out of [2,5]");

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

template <typename T>
GroupmateT<T>::GroupmateT()
    : id(nextId++), firstName("Ivan"), lastName("Ivanov"), age(18), marksCount(0), marks(nullptr) {
    ++count;
    std::cout << "[GroupmateT] default ctor | id=" << id << " | count=" << count << std::endl;
}

template <typename T>
GroupmateT<T>::GroupmateT(const std::string& fn, const std::string& ln, int a, const T* m, int cnt)
    : id(nextId++), firstName(fn), lastName(ln), age(a), marksCount(cnt), marks(nullptr) {
    if (cnt > 0) {
        marks = new T[cnt];
        for (int i = 0; i < cnt; ++i) marks[i] = m[i];
    }
    ++count;
    std::cout << "[GroupmateT] init ctor | id=" << id << " | count=" << count << std::endl;
    try { normalize(); }
    catch (...) { --count; delete[] marks; throw; }
}

template <typename T>
GroupmateT<T>::GroupmateT(const GroupmateT& o)
    : id(nextId++), firstName(o.firstName), lastName(o.lastName), age(o.age), marksCount(o.marksCount), marks(nullptr) {
    if (marksCount > 0) {
        marks = new T[marksCount];
        for (int i = 0; i < marksCount; ++i) marks[i] = o.marks[i];
    }
    ++count;
    std::cout << "[GroupmateT] copy ctor | id=" << id << " | count=" << count << std::endl;
}

template <typename T>
GroupmateT<T>& GroupmateT<T>::operator=(const GroupmateT& o) {
    std::cout << "[GroupmateT] operator= | id=" << id << " | count=" << count << std::endl;
    if (this == &o) return *this;
    firstName = o.firstName;
    lastName = o.lastName;
    age = o.age;
    delete[] marks;
    marksCount = o.marksCount;
    marks = nullptr;
    if (marksCount > 0) {
        marks = new T[marksCount];
        for (int i = 0; i < marksCount; ++i) marks[i] = o.marks[i];
    }
    return *this;
}

template <typename T>
GroupmateT<T>::~GroupmateT() {
    --count;
    delete[] marks;
    std::cout << "[GroupmateT] dtor | id=" << id << " | count=" << count << std::endl;
}

template <typename T>
std::string GroupmateT<T>::getFirstName() const { return firstName; }

template <typename T>
std::string GroupmateT<T>::getLastName() const { return lastName; }

template <typename T>
int GroupmateT<T>::getAge() const { return age; }

template <typename T>
int GroupmateT<T>::getMarksCount() const { return marksCount; }

template <typename T>
T GroupmateT<T>::getMark(int i) const {
    if (i < 0 || i >= marksCount) throw std::out_of_range("index out of range");
    return marks[i];
}

template <typename T>
unsigned GroupmateT<T>::getId() const { return id; }

template <typename T>
unsigned GroupmateT<T>::getCount() { return count; }

template <typename T>
void GroupmateT<T>::printCount() { std::cout << "Total " << class_name << ": " << count << std::endl; }

int main() {
    std::cout << "=== Demo ===" << std::endl;
    Groupmate a("petr", "petrov", 20, nullptr, 0);
    Groupmate b = a;
    const Groupmate c;
    Groupmate::printCount();
    std::cout << a << std::endl;
    std::cout << b << std::endl;
    std::cout << c << std::endl;
    return 0;
}