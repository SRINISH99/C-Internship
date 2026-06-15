#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

struct Student {
    int id;
    string name;
    float marks;
};

void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "Enter ID: ";
    cin >> s.id;
    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Marks: ";
    cin >> s.marks;

    file << s.id << " " << s.name << " " << s.marks << endl;
    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    Student s;

    cout << "\nID\tName\tMarks\n";
    cout << "-------------------------\n";

    while (file >> s.id >> s.name >> s.marks) {
        cout << s.id << "\t" << s.name << "\t" << s.marks << endl;
    }

    file.close();
}

void updateStudent() {
    vector<Student> students;
    Student s;
    int id, found = 0;

    ifstream file("students.txt");

    while (file >> s.id >> s.name >> s.marks)
        students.push_back(s);

    file.close();

    cout << "Enter Student ID to Update: ";
    cin >> id;

    for (auto &st : students) {
        if (st.id == id) {
            cout << "Enter New Name: ";
            cin >> st.name;
            cout << "Enter New Marks: ";
            cin >> st.marks;
            found = 1;
        }
    }

    ofstream out("students.txt");

    for (auto st : students)
        out << st.id << " " << st.name << " " << st.marks << endl;

    out.close();

    if (found)
        cout << "Record Updated Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

void deleteStudent() {
    vector<Student> students;
    Student s;
    int id, found = 0;

    ifstream file("students.txt");

    while (file >> s.id >> s.name >> s.marks)
        students.push_back(s);

    file.close();

    cout << "Enter Student ID to Delete: ";
    cin >> id;

    ofstream out("students.txt");

    for (auto st : students) {
        if (st.id != id)
            out << st.id << " " << st.name << " " << st.marks << endl;
        else
            found = 1;
    }

    out.close();

    if (found)
        cout << "Record Deleted Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}