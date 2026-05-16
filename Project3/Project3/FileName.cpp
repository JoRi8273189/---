#include <iostream>
#include <vector>
#include <string>

class Person {
protected:
    std::string name;
    int age;

public:
    Person() : name("N/A"), age(0) {}
    Person(std::string n, int a = 18) : name(n), age(a) {}
    virtual ~Person() {}
    virtual void printInfo() const {
        std::cout << "Name: " << name << ", Age: " << age;
    }
    void celebrateBirthday() { age++; std::cout << name << " turned " << age << "!\n"; }
    virtual void performDuty() = 0; 
};
class Student : public Person {
protected:
    std::string facultyNumber;
    double gpa;

public:
    Student() : Person(), facultyNumber("000000"), gpa(0.0) {}
    Student(std::string n, int a, std::string fn, double g = 4.0)
        : Person(n, a), facultyNumber(fn), gpa(g) {
    }
    void printInfo() const override {
        Person::printInfo();
        std::cout << " | Type: Student, Fac. No: " << facultyNumber << ", GPA: " << gpa << "\n";
    }
    void takeExam(double G) { this->gpa += G; this->gpa /= 2;  }
    void performDuty() override { std::cout << name << " is studying hard for the exam.\n"; }
};

class GraduateStudent : public Student { 
    std::string thesisTopic;
public:
    GraduateStudent() : Student(), thesisTopic("General") {}
    GraduateStudent(std::string n, int a, std::string fn, std::string topic = "Cloud Systems")
        : Student(n, a, fn), thesisTopic(topic) {
    }

    void printInfo() const override {
        Student::printInfo();
        std::cout << " Thesis Topic: " << thesisTopic << "\n";
    }

    void defendThesis() { std::cout << name << " is defending thesis: " << thesisTopic << "\n"; }
    void performDuty() override { defendThesis(); }
};

class PhDStudent : public GraduateStudent {
    int publications;
public:
    PhDStudent() : GraduateStudent(), publications(0) {}
    PhDStudent(std::string n, std::string topic, int pubs = 1)
        : GraduateStudent(n, 26, "D999", topic), publications(pubs) {
    }

    void printInfo() const override {
        GraduateStudent::printInfo();
        std::cout << " Publications count: " << publications << "\n";
    }

    void writePaper() { std::cout << name << " is writing a new scientific paper.\n"; }
    void performDuty() override { writePaper(); }
};

class Teacher : public Person {
protected:
    std::string subject;
public:
    Teacher() : Person(), subject("General") {}
    Teacher(std::string n, int a, std::string s = "C++") : Person(n, a), subject(s) {}

    void printInfo() const override {
        Person::printInfo();
        std::cout << " | Type: Teacher, Subject: " << subject << "\n";
    }

    void prepareLecture() { std::cout << "Teacher " << name << " is preparing " << subject << " lecture.\n"; }
    void performDuty() override { prepareLecture(); }
};

class HighSchoolTeacher : public Teacher {
    int yearsOfExperience;
public:
    HighSchoolTeacher() : Teacher(), yearsOfExperience(1) {}
    HighSchoolTeacher(std::string n, int a, std::string s, int y = 1)
        : Teacher(n, a, s), yearsOfExperience(y) {
    }

    void printInfo() const override {
        Teacher::printInfo();
        std::cout << " Years Of Experience: " << yearsOfExperience << "\n";
    }

    void napping() { std::cout << " " << name << " is taking a nap in the Math exam.\n"; }
    void performDuty() override { napping(); }
};


class Professor : public Teacher {
    std::string rank;
public:
    Professor() : Teacher(), rank("Assistant") {}
    Professor(std::string n, int a, std::string s, std::string r = "Professor")
        : Teacher(n, a, s), rank(r) {
    }

    void printInfo() const override {
        Teacher::printInfo();
        std::cout << " Rank: " << rank << "\n";
    }

    void conductExam() { std::cout << rank << " " << name << " is conducting the OOP exam.\n"; }
    void performDuty() override { conductExam(); }
};

class DepartmentHead : public Professor {
    std::string department;
public:
    DepartmentHead() : Professor(), department("Computing") {}
    DepartmentHead(std::string n, std::string dept)
        : Professor(n, 50, "Management", "Head of Dept."), department(dept) {
    }

    void printInfo() const override {
        Professor::printInfo();
        std::cout << " Department: " << department << "\n";
    }

    void holdMeeting() { std::cout << name << " is holding a meeting for " << department << ".\n"; }
    void performDuty() override { holdMeeting(); }
};

int main() {
    std::vector<Person*> units;
    units.push_back(new Student("Ivan Petrov", 19, "253053", 5.75)); 
    units.push_back(new GraduateStudent("Maria Boneva", 23, "254001"));
    units.push_back(new PhDStudent("Alex Georgiev", "Cybersecurity", 3));
    units.push_back(new Teacher("Engineer Todorov", 35, "Electronics"));
    units.push_back(new HighSchoolTeacher("Ms. Petrova", 67, "Math", 40));
    units.push_back(new Professor("Dr. Kaneva", 45, "OOP", "Associate Professor"));
    units.push_back(new DepartmentHead("Dr. Ivanov", "Computer Systems"));

    std::cout << "--- UNIVERSITY DATABASE ---\n\n";

    for (Person* p : units) {
        p->printInfo();
        p->performDuty();
        std::cout << "---------------------------\n";
    }

    for (Person* p : units) delete p;

    return 0;
}