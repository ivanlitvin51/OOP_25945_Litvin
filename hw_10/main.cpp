#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <utility>

class Person {
private:
    static unsigned count;
    static unsigned nextId;

protected:
    const unsigned id;
    std::string firstName;
    std::string lastName;
    int age;

    void normalizeBase() {
        if (firstName.empty()) throw std::invalid_argument("first name is empty");
        if (lastName.empty()) throw std::invalid_argument("last name is empty");
        if (age < 16 || age > 100) throw std::out_of_range("age out of [16,100]");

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

public:
    Person() : id(++nextId), firstName("Ivan"), lastName("Ivanov"), age(18) {
        ++count;
    }

    Person(const std::string& fn, const std::string& ln, int a)
        : id(++nextId), firstName(fn), lastName(ln), age(a) {
        ++count;
        normalizeBase();
    }

    Person(const Person& o)
        : id(++nextId), firstName(o.firstName), lastName(o.lastName), age(o.age) {
        ++count;
    }

    Person(Person&& o) noexcept
        : id(++nextId), firstName(std::move(o.firstName)),
          lastName(std::move(o.lastName)), age(o.age) {
        ++count;
    }

    Person& operator=(const Person& o) {
        if (this == &o) return *this;
        firstName = o.firstName;
        lastName = o.lastName;
        age = o.age;
        return *this;
    }

    Person& operator=(Person&& o) noexcept {
        if (this == &o) return *this;
        firstName = std::move(o.firstName);
        lastName = std::move(o.lastName);
        age = o.age;
        return *this;
    }

    virtual ~Person() { --count; }

    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    int getAge() const { return age; }
    unsigned getId() const { return id; }

    static unsigned getCount() { return count; }

    virtual void print() const {
        std::cout << "Person{id=" << id
                  << ", name=\"" << firstName << " " << lastName << "\""
                  << ", age=" << age << "}";
    }
};

unsigned Person::count = 0;
unsigned Person::nextId = 0;

class Groupmate : public Person {
private:
    int* marks;
    int marksCount;

    void normalizeMarks() {
        for (int i = 0; i < marksCount; ++i)
            if (marks[i] < 2 || marks[i] > 5) throw std::out_of_range("mark out of [2,5]");
    }

public:
    Groupmate() : Person(), marks(nullptr), marksCount(0) {}

    Groupmate(const std::string& fn, const std::string& ln, int a, const int* m, int cnt)
        : Person(fn, ln, a), marks(nullptr), marksCount(cnt) {
        if (cnt > 0) {
            marks = new int[cnt];
            for (int i = 0; i < cnt; ++i) marks[i] = m[i];
        }
        try { normalizeMarks(); }
        catch (...) { delete[] marks; throw; }
    }

    Groupmate(const Groupmate& o)
        : Person(o), marks(nullptr), marksCount(o.marksCount) {
        if (marksCount > 0) {
            marks = new int[marksCount];
            for (int i = 0; i < marksCount; ++i) marks[i] = o.marks[i];
        }
    }

    Groupmate(Groupmate&& o) noexcept
        : Person(std::move(o)), marks(o.marks), marksCount(o.marksCount) {
        o.marks = nullptr;
        o.marksCount = 0;
    }

    Groupmate& operator=(const Groupmate& o) {
        if (this == &o) return *this;
        Person::operator=(o);
        delete[] marks;
        marksCount = o.marksCount;
        marks = nullptr;
        if (marksCount > 0) {
            marks = new int[marksCount];
            for (int i = 0; i < marksCount; ++i) marks[i] = o.marks[i];
        }
        return *this;
    }

    Groupmate& operator=(Groupmate&& o) noexcept {
        if (this == &o) return *this;
        Person::operator=(std::move(o));
        delete[] marks;
        marks = o.marks;
        marksCount = o.marksCount;
        o.marks = nullptr;
        o.marksCount = 0;
        return *this;
    }

    ~Groupmate() override { delete[] marks; }

    int getMarksCount() const { return marksCount; }
    int getMark(int i) const {
        if (i < 0 || i >= marksCount) throw std::out_of_range("index out of range");
        return marks[i];
    }

    void setAge(int a) { age = a; normalizeBase(); }

    void print() const override {
        std::cout << "Groupmate{id=" << id
                  << ", name=\"" << firstName << " " << lastName << "\""
                  << ", age=" << age << ", marks=[";
        for (int i = 0; i < marksCount; ++i) {
            if (i) std::cout << ", ";
            std::cout << marks[i];
        }
        std::cout << "]}";
    }
};

class ExcellentStudent final : public Groupmate {
private:
    std::string scholarship;

protected:
    using Groupmate::marks;
    using Groupmate::marksCount;

public:
    ExcellentStudent() : Groupmate(), scholarship("increased") {}

    ExcellentStudent(const std::string& fn, const std::string& ln, int a,
                     const int* m, int cnt)
        : Groupmate(fn, ln, a, m, cnt), scholarship("increased") {
        for (int i = 0; i < cnt; ++i)
            if (m[i] != 5) throw std::invalid_argument("excellent student must have only 5s");
    }

    void print() const override {
        std::cout << "ExcellentStudent{id=" << id
                  << ", name=\"" << firstName << " " << lastName << "\""
                  << ", age=" << age << ", scholarship=" << scholarship << "}";
    }
};

int main() {
    int m1[] = {4, 5, 3};
    int m5[] = {5, 5, 5};

    Groupmate g("ivan", "petrov", 20, m1, 3);
    ExcellentStudent e("anna", "sidorova", 19, m5, 3);

    Person* p1 = &g;
    Person* p2 = &e;
    p1->print(); std::cout << std::endl;
    p2->print(); std::cout << std::endl;

    return 0;
}