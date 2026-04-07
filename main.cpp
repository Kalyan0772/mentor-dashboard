#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class Student {
private:
    int regNo;
    string name;
    int cat1, cat2, fat;
    int total;
    float average;
    char grade;

public:
    Student(int r, string n, int c1, int c2, int f) {
        regNo = r;
        name = n;
        cat1 = c1;
        cat2 = c2;
        fat = f;
        compute();
    }

    void compute() {
        total = cat1 + cat2 + fat;
        average = total / 3.0;

        if (average >= 80) grade = 'A';
        else if (average >= 60) grade = 'B';
        else if (average >= 50) grade = 'C';
        else grade = 'F';
    }

    int getRegNo() { return regNo; }
    int getTotal() { return total; }
    char getGrade() { return grade; }

    void updateMarks(int c1, int c2, int f) {
        cat1 = c1; cat2 = c2; fat = f;
        compute();
    }

    void display() {
        cout << "RegNo: " << regNo << " Name: " << name
             << " CAT1: " << cat1 << " CAT2: " << cat2
             << " FAT: " << fat << " Total: " << total
             << " Avg: " << average << " Grade: " << grade << endl;
    }

    string toFile() {
        return to_string(regNo) + " " + name + " " + to_string(cat1) + " " + to_string(cat2) + " " + to_string(fat);
    }
};

class StudentManager {
private:
    vector<Student> students;

public:
    void load() {
        ifstream file("students.txt");
        int r, c1, c2, f;
        string n;
        while (file >> r >> n >> c1 >> c2 >> f) {
            students.push_back(Student(r, n, c1, c2, f));
        }
    }

    void save() {
        ofstream file("students.txt");
        for (auto &s : students)
            file << s.toFile() << endl;
    }

    void addStudent() {
        int r, c1, c2, f;
        string n;
        cout << "Enter RegNo Name CAT1 CAT2 FAT: ";
        cin >> r >> n >> c1 >> c2 >> f;

        for (auto &s : students)
            if (s.getRegNo() == r) {
                cout << "Duplicate RegNo!\n";
                return;
            }

        students.push_back(Student(r, n, c1, c2, f));
        save();
    }

    void searchStudent() {
        int r;
        cout << "Enter RegNo: ";
        cin >> r;
        for (auto &s : students)
            if (s.getRegNo() == r) {
                s.display();
                return;
            }
        cout << "Not found\n";
    }

    void updateStudent() {
        int r;
        cout << "Enter RegNo: ";
        cin >> r;
        for (auto &s : students)
            if (s.getRegNo() == r) {
                int c1, c2, f;
                cout << "Enter new marks: ";
                cin >> c1 >> c2 >> f;
                s.updateMarks(c1, c2, f);
                save();
                return;
            }
        cout << "Not found\n";
    }

    void deleteStudent() {
        int r;
        cout << "Enter RegNo: ";
        cin >> r;
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getRegNo() == r) {
                char confirm;
                cout << "Confirm delete (y/n): ";
                cin >> confirm;
                if (confirm == 'y') {
                    students.erase(students.begin() + i);
                    save();
                }
                return;
            }
        }
        cout << "Not found\n";
    }

    void reports() {
        if (students.empty()) return;

        int maxT = -1, minT = 9999, sum = 0;
        for (auto &s : students) {
            int t = s.getTotal();
            maxT = max(maxT, t);
            minT = min(minT, t);
            sum += t;
        }

        cout << "Topper(s):\n";
        for (auto &s : students)
            if (s.getTotal() == maxT) s.display();

        cout << "Highest: " << maxT << " Lowest: " << minT
             << " Avg Total: " << sum / students.size() << endl;

        int A=0,B=0,C=0,F=0;
        for (auto &s : students) {
            if (s.getGrade()=='A') A++;
            else if (s.getGrade()=='B') B++;
            else if (s.getGrade()=='C') C++;
            else F++;
        }

        cout << "Grades -> A:"<<A<<" B:"<<B<<" C:"<<C<<" F:"<<F<<endl;
    }
};

int main() {
    StudentManager sm;
    sm.load();

    int choice;
    do {
        cout << "\n1.Add 2.Search 3.Update 4.Delete 5.Reports 6.Exit\n";
        cin >> choice;

        switch(choice) {
            case 1: sm.addStudent(); break;
            case 2: sm.searchStudent(); break;
            case 3: sm.updateStudent(); break;
            case 4: sm.deleteStudent(); break;
            case 5: sm.reports(); break;
        }
    } while(choice != 6);

    return 0;
}