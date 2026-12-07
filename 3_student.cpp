#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
using namespace std;
struct Student {
    string name;
    int age;
    double gpa;
};
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
string readName() {
    string name;
    while (true) {
        cout << "Студенттің аты-жөні: ";
        getline(cin, name);
        if (!name.empty()) {
            return name;
        }
        cout << "Қате: аты-жөні бос болмауы керек!" << endl;
    }
}
int readAge() {
    int age;
    while (true) {
        cout << "Жасы (16-60): ";
        if (cin >> age && age >= 16 && age <= 60) {
            clearInput();
            return age;
        }
        cout << "Қате: жас 16 мен 60 аралығында болуы керек!" << endl;
        clearInput();
    }
}
double readGpa() {
    double gpa;
    while (true) {
        cout << "Орташа балы (0-4): ";
        if (cin >> gpa && gpa >= 0 && gpa <= 4) {
            clearInput();
            return gpa;
        }
        cout << "Қате: орташа бал 0 мен 4 аралығында болуы керек!" << endl;
        clearInput();
    }
}
Student inputStudent() {
    Student s;
    s.name = readName();
    s.age = readAge();
    s.gpa = readGpa();
    return s;
}
void printStudent(const Student& s) {
    cout << "\n===== СТУДЕНТ ТУРАЛЫ АҚПАРАТ =====" << endl;
    cout << "Аты-жөні      : " << s.name << endl;
    cout << "Жасы          : " << s.age << endl;
    cout << fixed << setprecision(2);
    cout << "Орташа балы   : " << s.gpa << endl;
    cout << "==================================" << endl;
}
int main() {
    Student student = inputStudent();
    printStudent(student);
    return 0;
}
