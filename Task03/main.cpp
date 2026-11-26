#include <iostream>
#include <string>

class Address {
    std::string city;
    int pin;
public:
    Address(std::string c, int p) : city(std::move(c)), pin(p) {
        std::cout << "Address constructed\n";
    }
    ~Address() { std::cout << "Address destroyed\n"; }
    std::string str() const { return city + "-" + std::to_string(pin); }
};

class Course {
    std::string title;
public:
    explicit Course(std::string t) : title(std::move(t)) {
        std::cout << "Course constructed\n";
    }
    ~Course() { std::cout << "Course destroyed\n"; }
};

class Person {
protected:
    std::string name;
    int age;
    Address address;
public:
    Person(std::string n, int a, std::string city, int pin)
        : name(std::move(n)), age(a), address(std::move(city), pin) {
        std::cout << "Person constructed\n";
    }
    virtual ~Person() { std::cout << "Person destroyed\n"; }
};

class Student : public Person {
    long long regNo;
    Course course;
public:
    Student(std::string n, int a, long long r, std::string city, int pin, std::string c)
        : Person(std::move(n), a, std::move(city), pin), regNo(r), course(std::move(c)) {
        std::cout << "Student constructed\n";
    }
    ~Student() override { std::cout << "Student destroyed\n"; }
    void print() const {
        std::cout << regNo << " " << name << " (" << age << ") " << address.str() << '\n';
    }
};

class Staff : public Person {
    std::string department;
public:
    Staff(std::string n, int a, std::string city, int pin, std::string d)
        : Person(std::move(n), a, std::move(city), pin), department(std::move(d)) {
        std::cout << "Staff constructed\n";
    }
    ~Staff() override { std::cout << "Staff destroyed\n"; }
};

class TeachingAssistant : public Student {
    std::string assignedLab;
public:
    TeachingAssistant(std::string n, int a, long long r, std::string city, int pin,
                      std::string c, std::string lab)
        : Student(n, a, r, city, pin, c), assignedLab(std::move(lab)) {
        std::cout << "TeachingAssistant constructed\n";
    }
    ~TeachingAssistant() override { std::cout << "TeachingAssistant destroyed\n"; }
};

int main() {
    std::cout << "-- Student --\n";
    { Student s("Kavya", 19, 192311001, "Salem", 636001, "OOP"); s.print(); }
    std::cout << "-- Staff --\n";
    { Staff s("Ravi", 40, "Chennai", 600001, "CSE"); }
    std::cout << "-- TeachingAssistant --\n";
    { TeachingAssistant t("Maya", 22, 192311002, "Madurai", 625001, "OOP", "Lab 2"); }
    std::cout << "-- Required initializer-list example --\n";
    class SimpleStudent : public Person {
        long long regNo;
        Address home;
    public:
        SimpleStudent(const std::string& n, int a, long long r, const std::string& city, int pin)
            : Person(n, a, city, pin), regNo(r), home(city, pin) {}
        void show() const { std::cout << regNo << ' ' << name << " (" << age << ") " << home.str() << '\n'; }
    };
    SimpleStudent example("Kavya", 19, 192311001, "Salem", 636001);
    example.show();
}
