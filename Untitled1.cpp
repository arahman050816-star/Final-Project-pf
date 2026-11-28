#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
using namespace std;
struct Student
{
    int studentId;
    char name[40];
    int age;
    char gender[8];
    char contact[12];
};
struct Teacher
{
    int teacherId;
    char name[40];
    char department[30];
    int experience;
    char course[30];
};
struct Attendance
{
    int studentId;
    int teacherId;
    char date[12];
    char status[8];
};
struct MarkRecord
{
    int studentId;
    char subject[10];
    char component[12];
    int marks;
};
bool adminLogin();
void cleanStudents();
void cleanTeachers();
void cleanAttendance();
void cleanMarks();
Student* loadStudents(int &count);
Teacher* loadTeachers(int &count);
void saveStudents(Student *stud, int count);
void saveTeachers(Teacher *teach, int count);
Student* findStudentById(Student *stud, int count, int id);
void addStudent(Student *&stud, int &count);
void updateStudent(Student *stud, int count);
void deleteStudent(Student *&stud, int &count);
void viewStudents(Student *stud, int count);
void addTeacher(Teacher *&teach, int &count);
void updateTeacher(Teacher *teach, int count);
void deleteTeacher(Teacher *&teach, int &count);
void viewTeachers(Teacher *teach, int count);
void removeRecordsOfStudent(int id);
void markAttendance(Student *stud, int studentCount, Teacher *teach, int teacherCount);
void viewAttendance();
int attendancePercent(int studentId, int teacherId);
void viewAttendanceSummary(Student *stud, int count);
void viewMarks(Student *stud, int count);
void updateMarks(Student *stud, int studentCount, Teacher *teach, int teacherCount);
void deleteMarks();
void quizStatsBySubject();
void searchStudentByIdOrName(Student *stud, int count);
void searchTeacherByDepartment(Teacher *teach, int count);
void sortTeachersByExperience(Teacher *teach, int count);
void topThreeStudents(Student *stud, int studCount);

int main()
{
    if (!adminLogin())
        return 0;

    cleanStudents();
    cleanTeachers();
    cleanAttendance();
    cleanMarks();

    int studentCount = 0, teacherCount = 0;
    Student *stud = loadStudents(studentCount);
    Teacher *teach = loadTeachers(teacherCount);

    int choice = 0;
    do
    {
        cout << "\n====================================";
        cout << "\n      UNIVERSITY MANAGEMENT SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Student Management";
        cout << "\n2. Teacher Management";
        cout << "\n3. Attendance Management";
        cout << "\n4. Marks Management";
        cout << "\n5. Search Student (ID / Exact Name)";
        cout << "\n6. Search Teacher by Department";
        cout << "\n7. Sort Teachers by Experience";
        cout << "\n8. Top 3 Students (Bonus)";
        cout << "\n9. Exit";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
            cout << "\nInvalid input! Please enter a number.\n";
            continue;
        }

        if (choice == 1)
        {
            int subChoice = 0;
            cout << "\n--- Student Management ---";
            cout << "\n1. Add Student";
            cout << "\n2. Update Student";
            cout << "\n3. Delete Student";
            cout << "\n4. View Students";
            cout << "\nEnter choice: ";

            if (!(cin >> subChoice))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "\nInvalid choice!\n";
            }
            else if (subChoice == 1) addStudent(stud, studentCount);
            else if (subChoice == 2) updateStudent(stud, studentCount);
            else if (subChoice == 3) deleteStudent(stud, studentCount);
            else if (subChoice == 4) viewStudents(stud, studentCount);
            else cout << "\nInvalid choice!\n";
        }
        else if (choice == 2)
        {
            int subChoice = 0;
            cout << "\n--- Teacher Management ---";
            cout << "\n1. Add Teacher";
            cout << "\n2. Update Teacher";
            cout << "\n3. Delete Teacher";
            cout << "\n4. View Teachers";
            cout << "\nEnter choice: ";

            if (!(cin >> subChoice))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "\nInvalid choice!\n";
            }
            else if (subChoice == 1) addTeacher(teach, teacherCount);
            else if (subChoice == 2) updateTeacher(teach, teacherCount);
            else if (subChoice == 3) deleteTeacher(teach, teacherCount);
            else if (subChoice == 4) viewTeachers(teach, teacherCount);
            else cout << "\nInvalid choice!\n";
        }
        else if (choice == 3)
        {
            int subChoice = 0;
            cout << "\n--- Attendance Management ---";
            cout << "\n1. Mark Attendance";
            cout << "\n2. View All Attendance";
            cout << "\n3. Student Attendance Summary";
            cout << "\n4. Class Attendance Percentage";
            cout << "\nEnter choice: ";

            if (!(cin >> subChoice))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "\nInvalid choice!\n";
            }
            else if (subChoice == 1)
                markAttendance(stud, studentCount, teach, teacherCount);
            else if (subChoice == 2)
                viewAttendance();
            else if (subChoice == 3)
                viewAttendanceSummary(stud, studentCount);
            else if (subChoice == 4)
            {
                int sid, tid;
                cout << "Enter Student ID: ";
                cin >> sid;
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "\nInvalid ID!\n";
                }
                else
                {
                    cout << "Enter Teacher ID: ";
                    cin >> tid;
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "\nInvalid ID!\n";
                    }
                    else
                        cout << "Attendance Percentage: " << attendancePercent(sid, tid) << "%\n";
                }
            }
            else
                cout << "\nInvalid choice!\n";
        }
        else if (choice == 4)
        {
            int subChoice = 0;
            cout << "\n--- Marks Management ---";
            cout << "\n1. View Student Marks Sheet";
            cout << "\n2. Update Marks";
            cout << "\n3. Delete Marks";
            cout << "\n4. Quiz Stats by Subject (Avg / High / Low)";
            cout << "\nEnter choice: ";

            if (!(cin >> subChoice))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "\nInvalid choice!\n";
            }
            else if (subChoice == 1)
                viewMarks(stud, studentCount);
            else if (subChoice == 2)
                updateMarks(stud, studentCount, teach, teacherCount);
            else if (subChoice == 3)
                deleteMarks();
            else if (subChoice == 4)
                quizStatsBySubject();
            else
                cout << "\nInvalid choice!\n";
        }
        else if (choice == 5)
        {
            searchStudentByIdOrName(stud, studentCount);
        }
        else if (choice == 6)
        {
            searchTeacherByDepartment(teach, teacherCount);
        }
        else if (choice == 7)
        {
            sortTeachersByExperience(teach, teacherCount);
            viewTeachers(teach, teacherCount);
        }
        else if (choice == 8)
        {
            topThreeStudents(stud, studentCount);
        }
        else if (choice == 9)
        {
            cout << "\nExiting program and freeing memory...\n";
        }
        else
        {
            cout << "\nInvalid choice! Please select 1 to 9.\n";
        }

    } while (choice != 9);

    delete[] stud;
    delete[] teach;

    stud = NULL;
    teach = NULL;

    return 0;
}

bool adminLogin()
{
    char password[20];
    const char correctPassword[] = "pass";
    int attempts = 0;

    while (attempts < 3)
    {
        cout << "\nEnter Admin Password: ";
        cin >> password;
        if (strcmp(password, correctPassword) == 0)
        {
            cout << "\nLogin Successful!\n";
            return true;
        }
        attempts++;
        cout << "\nIncorrect Password!\n";
    }
    cout << "\nAccess Denied!\n";
    return false;
}

void cleanStudents()
{
    ifstream input("students.txt");
    if (!input)
    {
        cout << "\nStudent file not found.\n";
        return;
    }

    int count = 0;
    char line[250];
    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
        }
        count++;
    }
    input.clear();
    input.seekg(0);

    Student *s = new Student[count];
    int valid = 0, invalid = 0;

    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
            invalid++;
            continue;
        }

        char *f[6];
        int n = 0;
        char *tok = strtok(line, ",\r");
        while (tok != NULL && n < 6)
        {
            f[n++] = tok;
            tok = strtok(NULL, ",\r");
        }
        if (n == 0)
            continue;

        bool ok = (n == 5);
        int numeric[2] = {0, 2};
        for (int q = 0; ok && q < 2; q++)
        {
            int len = strlen(f[numeric[q]]);
            if (len > 9)
                ok = false;
            for (int k = 0; ok && k < len; k++)
            {
                if (f[numeric[q]][k] < '0' || f[numeric[q]][k] > '9')
                    ok = false;
            }
        }

        if (ok)
        {
            if (atoi(f[0]) <= 0 || atoi(f[2]) < 16 || atoi(f[2]) > 40)
                ok = false;
            if (strlen(f[1]) >= 40 || f[1][0] == ' ')
                ok = false;
            for (int k = 0; ok && f[1][k] != '\0'; k++)
            {
                if (!((f[1][k] >= 'A' && f[1][k] <= 'Z') ||
                      (f[1][k] >= 'a' && f[1][k] <= 'z') || f[1][k] == ' '))
                    ok = false;
            }
            if (strcmp(f[3], "Male") != 0 && strcmp(f[3], "Female") != 0)
                ok = false;
            if (strlen(f[4]) != 11 || f[4][0] != '0' || f[4][1] != '3')
                ok = false;
            for (int k = 0; ok && k < 11; k++)
            {
                if (f[4][k] < '0' || f[4][k] > '9')
                    ok = false;
            }
            if (ok && findStudentById(s, valid, atoi(f[0])) != NULL)
                ok = false;
        }

        if (ok)
        {
            s[valid].studentId = atoi(f[0]);
            strcpy(s[valid].name, f[1]);
            s[valid].age = atoi(f[2]);
            strcpy(s[valid].gender, f[3]);
            strcpy(s[valid].contact, f[4]);
            valid++;
        }
        else
            invalid++;
    }
    input.close();

    saveStudents(s, valid);
    delete[] s;

    cout << "\nStudent File Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}

void cleanTeachers()
{
    ifstream input("teachers.txt");
    if (!input)
    {
        cout << "\nTeacher file not found.\n";
        return;
    }

    int count = 0;
    char line[250];
    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
        }
        count++;
    }
    input.clear();
    input.seekg(0);

    Teacher *t = new Teacher[count];
    int valid = 0, invalid = 0;

    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
            invalid++;
            continue;
        }

        char *f[6];
        int n = 0;
        char *tok = strtok(line, ",\r");
        while (tok != NULL && n < 6)
        {
            f[n++] = tok;
            tok = strtok(NULL, ",\r");
        }
        if (n == 0)
            continue;

        bool ok = (n == 5);
        int numeric[2] = {0, 3};
        for (int q = 0; ok && q < 2; q++)
        {
            int len = strlen(f[numeric[q]]);
            if (len > 9)
                ok = false;
            for (int k = 0; ok && k < len; k++)
            {
                if (f[numeric[q]][k] < '0' || f[numeric[q]][k] > '9')
                    ok = false;
            }
        }

        if (ok)
        {
            if (atoi(f[0]) <= 0 || atoi(f[3]) > 45)
                ok = false;
            if (strlen(f[1]) >= 40 || f[1][0] == ' ' || strlen(f[2]) >= 30 || f[2][0] == ' ')
                ok = false;
            for (int k = 0; ok && f[1][k] != '\0'; k++)
            {
                if (!((f[1][k] >= 'A' && f[1][k] <= 'Z') ||
                      (f[1][k] >= 'a' && f[1][k] <= 'z') || f[1][k] == ' '))
                    ok = false;
            }
            for (int k = 0; ok && f[2][k] != '\0'; k++)
            {
                if (!((f[2][k] >= 'A' && f[2][k] <= 'Z') ||
                      (f[2][k] >= 'a' && f[2][k] <= 'z') || f[2][k] == ' '))
                    ok = false;
            }
            if (strlen(f[4]) > 9)
                ok = false;
            for (int k = 0; ok && f[4][k] != '\0'; k++)
            {
                if (!((f[4][k] >= 'A' && f[4][k] <= 'Z') ||
                      (f[4][k] >= 'a' && f[4][k] <= 'z') ||
                      (f[4][k] >= '0' && f[4][k] <= '9')))
                    ok = false;
            }
            for (int k = 0; ok && k < valid; k++)
            {
                if (t[k].teacherId == atoi(f[0]))
                    ok = false;
            }
        }

        if (ok)
        {
            t[valid].teacherId = atoi(f[0]);
            strcpy(t[valid].name, f[1]);
            strcpy(t[valid].department, f[2]);
            t[valid].experience = atoi(f[3]);
            strcpy(t[valid].course, f[4]);
            valid++;
        }
        else
            invalid++;
    }
    input.close();

    saveTeachers(t, valid);
    delete[] t;

    cout << "\nTeacher File Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}

void cleanAttendance()
{
    ifstream input("attendance.txt");
    if (!input)
    {
        cout << "\nAttendance file not found.\n";
        return;
    }

    int count = 0;
    char line[250];
    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
        }
        count++;
    }
    input.clear();
    input.seekg(0);

    int studentCount = 0, teacherCount = 0;
    Student *stud = loadStudents(studentCount);
    Teacher *teach = loadTeachers(teacherCount);

    Attendance *a = new Attendance[count];
    int valid = 0, invalid = 0;
    bool firstLine = true;

    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
            invalid++;
            firstLine = false;
            continue;
        }

        if (firstLine)
        {
            firstLine = false;
            if (line[0] < '0' || line[0] > '9')
                continue;
        }

        char *f[6];
        int n = 0;
        char *tok = strtok(line, ",\r");
        while (tok != NULL && n < 6)
        {
            f[n++] = tok;
            tok = strtok(NULL, ",\r");
        }
        if (n == 0)
            continue;

        bool ok = (n == 4);
        int numeric[2] = {0, 1};
        for (int q = 0; ok && q < 2; q++)
        {
            int len = strlen(f[numeric[q]]);
            if (len > 9)
                ok = false;
            for (int k = 0; ok && k < len; k++)
            {
                if (f[numeric[q]][k] < '0' || f[numeric[q]][k] > '9')
                    ok = false;
            }
        }

        if (ok)
        {
            if (atoi(f[0]) <= 0 || atoi(f[1]) <= 0)
                ok = false;
            if (strcmp(f[3], "Present") != 0 && strcmp(f[3], "Absent") != 0)
                ok = false;
            if (findStudentById(stud, studentCount, atoi(f[0])) == NULL)
                ok = false;

            bool teacherFound = false;
            for (int k = 0; k < teacherCount; k++)
            {
                if (teach[k].teacherId == atoi(f[1]))
                    teacherFound = true;
            }
            if (!teacherFound)
                ok = false;

            if (strlen(f[2]) != 10)
                ok = false;
            for (int k = 0; ok && k < 10; k++)
            {
                if (k == 4 || k == 7)
                {
                    if (f[2][k] != '-')
                        ok = false;
                }
                else if (f[2][k] < '0' || f[2][k] > '9')
                    ok = false;
            }
            if (ok)
            {
                int year = (f[2][0] - '0') * 1000 + (f[2][1] - '0') * 100 + (f[2][2] - '0') * 10 + (f[2][3] - '0');
                int month = (f[2][5] - '0') * 10 + (f[2][6] - '0');
                int day = (f[2][8] - '0') * 10 + (f[2][9] - '0');
                int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
                if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
                    days[1] = 29;
                if (year < 1900 || month < 1 || month > 12 || day < 1 || day > days[month - 1])
                    ok = false;
            }

            for (int k = 0; ok && k < valid; k++)
            {
                if (a[k].studentId == atoi(f[0]) && a[k].teacherId == atoi(f[1]) &&
                    strcmp(a[k].date, f[2]) == 0)
                    ok = false;
            }
        }

        if (ok)
        {
            a[valid].studentId = atoi(f[0]);
            a[valid].teacherId = atoi(f[1]);
            strcpy(a[valid].date, f[2]);
            strcpy(a[valid].status, f[3]);
            valid++;
        }
        else
            invalid++;
    }
    input.close();

    ofstream output("attendance.txt");
    output << "StudentID,TeacherID,Date,Status\n";
    for (int i = 0; i < valid; i++)
        output << a[i].studentId << "," << a[i].teacherId << ","
               << a[i].date << "," << a[i].status << endl;
    output.close();

    delete[] a;
    delete[] stud;
    delete[] teach;

    cout << "\nAttendance File Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}

void cleanMarks()
{
    ifstream input("marks.txt");
    if (!input)
    {
        cout << "\nMarks file not found.\n";
        return;
    }

    int count = 0;
    char line[250];
    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
        }
        count++;
    }
    input.clear();
    input.seekg(0);

    int studentCount = 0, teacherCount = 0;
    Student *stud = loadStudents(studentCount);
    Teacher *teach = loadTeachers(teacherCount);

    MarkRecord *m = new MarkRecord[count];
    int valid = 0, invalid = 0;
    bool firstLine = true;

    while (!input.eof())
    {
        input.getline(line, 250);
        if (input.fail() && !input.eof())
        {
            input.clear();
            input.ignore(10000, '\n');
            invalid++;
            firstLine = false;
            continue;
        }

        if (firstLine)
        {
            firstLine = false;
            if (line[0] < '0' || line[0] > '9')
                continue;
        }

        char *f[6];
        int n = 0;
        char *tok = strtok(line, ",\r");
        while (tok != NULL && n < 6)
        {
            f[n++] = tok;
            tok = strtok(NULL, ",\r");
        }
        if (n == 0)
            continue;

        bool ok = (n == 4);
        int numeric[2] = {0, 3};
        for (int q = 0; ok && q < 2; q++)
        {
            int len = strlen(f[numeric[q]]);
            if (len > 9)
                ok = false;
            for (int k = 0; ok && k < len; k++)
            {
                if (f[numeric[q]][k] < '0' || f[numeric[q]][k] > '9')
                    ok = false;
            }
        }

        if (ok)
        {
            if (atoi(f[0]) <= 0 || atoi(f[3]) > 100)
                ok = false;
            if (strlen(f[1]) > 9 || strlen(f[2]) > 11)
                ok = false;
            for (int k = 0; ok && f[1][k] != '\0'; k++)
            {
                if (!((f[1][k] >= 'A' && f[1][k] <= 'Z') ||
                      (f[1][k] >= 'a' && f[1][k] <= 'z') ||
                      (f[1][k] >= '0' && f[1][k] <= '9')))
                    ok = false;
            }
            for (int k = 0; ok && f[2][k] != '\0'; k++)
            {
                if (!((f[2][k] >= 'A' && f[2][k] <= 'Z') ||
                      (f[2][k] >= 'a' && f[2][k] <= 'z') ||
                      (f[2][k] >= '0' && f[2][k] <= '9')))
                    ok = false;
            }
            if (ok && findStudentById(stud, studentCount, atoi(f[0])) == NULL)
                ok = false;

            bool courseFound = false;
            for (int k = 0; k < teacherCount; k++)
            {
                if (strcmp(teach[k].course, f[1]) == 0)
                    courseFound = true;
            }
            if (!courseFound)
                ok = false;

            for (int k = 0; ok && k < valid; k++)
            {
                if (m[k].studentId == atoi(f[0]) && strcmp(m[k].subject, f[1]) == 0 &&
                    strcmp(m[k].component, f[2]) == 0)
                    ok = false;
            }
        }

        if (ok)
        {
            m[valid].studentId = atoi(f[0]);
            strcpy(m[valid].subject, f[1]);
            strcpy(m[valid].component, f[2]);
            m[valid].marks = atoi(f[3]);
            valid++;
        } 
        else
            invalid++;
    }
    input.close();

    ofstream output("marks.txt");
    output << "StudentID,Subject,Component,Marks\n";
    for (int i = 0; i < valid; i++)
        output << m[i].studentId << "," << m[i].subject << ","
               << m[i].component << "," << m[i].marks << endl;
    output.close();

    delete[] m;
    delete[] stud;
    delete[] teach;

    cout << "\nMarks File Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}

Student* loadStudents(int &count)
{
    count = 0;
    ifstream input("students.txt");
    if (!input) 
    {
    	cout<<"\nFile opening fail.\n";
	}
    Student s;
    while (input >> s.studentId)
    {
        input.ignore();
        input.getline(s.name, 40, ',');
        input >> s.age;
        input.ignore();
        input.getline(s.gender, 8, ',');
        input.getline(s.contact, 12);
        count++;
    }
    input.close();
    input.open("students.txt");
    Student *student_data = new Student[count];
    int i = 0;
    while (i < count )
    {
    	input >> student_data[i].studentId;
        input.ignore();
        input.getline(student_data[i].name, 40, ',');
        input >> student_data[i].age;
        input.ignore();
        input.getline(student_data[i].gender, 8, ',');
        input.getline(student_data[i].contact, 12);
        i++;
    }
    input.close();
    count = i;
    return student_data;
}

Teacher* loadTeachers(int &count)
{
    count = 0;
    ifstream input("teachers.txt");
    if (!input) 
    {
    	cout<<"\nFile opening fail.\n";
	}
    Teacher t;
    while (input >> t.teacherId)
    {
        input.ignore();
        input.getline(t.name, 40, ',');
        input.getline(t.department, 30, ',');
        input >> t.experience;
        input.ignore();
        input.getline(t.course, 30);
        count++;
    }
    input.close();
    input.open("teachers.txt");
    Teacher *teachers_data = new Teacher[count];
    int i = 0;
    while (i < count)
    {
    	input >> teachers_data[i].teacherId;
        input.ignore();
        input.getline(teachers_data[i].name, 40, ',');
        input.getline(teachers_data[i].department, 30, ',');
        input >> teachers_data[i].experience;
        input.ignore();
        input.getline(teachers_data[i].course, 30);
        i++;
    }
    input.close();
    count = i;
    return teachers_data;
}

void saveStudents(Student *stud,int count)
{
    ofstream output("students.txt");
    for (int i = 0; i < count; i++)
    {
    	output<<stud[i].studentId<<","<<stud[i].name<<","<<stud[i].age<<","<<stud[i].gender<<","<<stud[i].contact<<endl;
	}
}

void saveTeachers(Teacher *teach,int count)
{
    ofstream output("teachers.txt");
    for (int i = 0; i < count; i++)
    {
    	output<<teach[i].teacherId<<","<<teach[i].name<<","<<teach[i].department<<","<<teach[i].experience<<","<<teach[i].course<<endl;
	}
        
}
void addStudent(Student *&stud,int &count)
{
    Student s;
    cout<<"\nEnter Student ID: ";
    cin>>s.studentId;
    cin.ignore(1000, '\n');
    cout<<"Enter Student Name: ";
	cin.getline(s.name,40);
    cout<<"Enter Age: ";
    cin>>s.age;
    cin.ignore(1000,'\n');
    cout<<"Enter Gender: ";
    cin.getline(s.gender,8);
    cout<<"Enter Contact: ";
    cin.getline(s.contact,12);
    Student *temp = new Student[count + 1];
    for(int i=0;i<count;i++)
    {
        temp[i]=stud[i];
    }
    temp[count]=s;
    delete[] stud;
    stud=temp;
    count++;
    saveStudents(stud,count);
    cout<<"\nStudent added successfully!\n";
}

void updateStudent(Student *stud, int count)
{ int id;
    cout<<"\nEnter Student ID to update: ";
    cin>>id;

    Student *s=findStudentById(stud,count,id);
    cin.ignore(1000, '\n');
    cout << "Enter New Name: ";
    cin.getline(s->name, 40);
    cout << "Enter New Age: ";
    cin >> s->age;
    cin.ignore(1000, '\n');
    cout << "Enter New Gender: ";
    cin.getline(s->gender, 8);
    cout<< "Enter New Contact: ";
    cin.getline(s->contact, 12);
    saveStudents(stud, count);
    cout << "\nStudent updated successfully!\n";
}
void deleteStudent(Student *&stud, int &count)
{
    int id;
    cout << "\nEnter Student ID to delete: ";
    cin >> id;
    int pos;
    for (int i = 0; i < count; i++)
    {
        if (stud[i].studentId == id)
        {
            pos = i;
            break;
        }
    }
    Student *temp = NULL;
    if (count > 1)
    {
        temp = new Student[count - 1];
        int k = 0;
        for (int i = 0; i < count; i++)
        {
            if (i != pos)
            {
                temp[k] = stud[i];
                k++;
            }
        }
    }
    delete[] stud;
    stud = temp;
    count--;
    saveStudents(stud, count);
    removeRecordsOfStudent(id);
    cout << "\nStudent deleted.\n";
}

void viewStudents(Student *stud,int count)
{
    cout << "\nSTUDENTS \n";
    for (int i = 0; i < count; i++)
    {
        cout<< "ID: "<<stud[i].studentId<< " Name: "<<stud[i].name<< " Age: "<<stud[i].age<< " Gender: "<<stud[i].gender<< " Contact: "<<stud[i].contact << endl;
    }
}

Student* findStudentById(Student *stud,int count,int id)
{
    for (int i = 0;i<count;i++)
    {
    	if (stud[i].studentId == id) 
        {
        	return &stud[i];
		}
	}
			return NULL;
}

void addTeacher(Teacher *&teach,int &count)
{
    Teacher t;

    cout<<"\nEnter Teacher ID: ";
    cin>>t.teacherId;
    for(int i=0;i<count;i++)
    {
        if(teach[i].teacherId==t.teacherId)
        {
            cout<<"\nTeacher ID already exists!\n";
            return ;
        }
    }

    cin.ignore(1000, '\n');

    cout<<"Enter Name: ";
    cin.getline(t.name, 40);

    cout<<"Enter Department: ";
    cin.getline(t.department, 30);

    cout<<"Enter Experience: ";
    cin>>t.experience;

    cin.ignore(1000, '\n');

    cout<<"Enter Course: ";
    cin.getline(t.course, 30);
    Teacher *temp = new Teacher[count + 1];

    for(int i=0;i<count;i++)
    {
        temp[i]=teach[i];
    }

    temp[count]=t;

    delete[] teach;

    teach = temp;
    count++;

    saveTeachers(teach,count);

    cout<<"\nTeacher added successfully!\n";
}
void updateTeacher(Teacher *teach,int count)
{
    int id;
    int position = -1;

    cout << "\nEnter Teacher ID to update: ";
    cin >> id;
    for(int i=0;i<count;i++)
    {
        if(teach[i].teacherId==id)
        {
            position=i;
            break;
        }
    }

    if(position== -1)
    {
        cout<<"\nTeacher not found!\n";
        return;
    }

    cin.ignore(1000,'\n');

    cout<<"Enter New Name: ";
    cin.getline(teach[position].name, 40);

    cout<<"Enter New Department: ";
    cin.getline(teach[position].department, 30);

    cout<<"Enter New Experience: ";
    cin>>teach[position].experience;

    cin.ignore(1000,'\n');

    cout<<"Enter New Course: ";
    cin.getline(teach[position].course, 30);

    saveTeachers(teach, count);

    cout<<"\nTeacher updated successfully!\n";
}

void deleteTeacher(Teacher *&teach, int &count)
{
    int id;
    int position = -1;

    cout<<"\nEnter Teacher ID to delete: ";
    cin>>id;
    for(int i=0;i<count;i++)
    {
        if(teach[i].teacherId == id)
        {
            position = i;
            break;
        }
    }
    if(position == -1)
    {
        cout << "\nTeacher not found!\n";
        return;
    }
    Teacher *temp = NULL;
    if(count > 1)
    {
        temp = new Teacher[count - 1];

        int j = 0;

        for(int i = 0; i < count; i++)
        {
            if(i != position)
            {
                temp[j] = teach[i];
                j++;
            }
        }
    }

    delete[] teach;

    teach = temp;
    count--;

    saveTeachers(teach, count);

    cout << "\nTeacher deleted successfully!\n";
}

void viewTeachers(Teacher *teach, int count)
{
    if (count == 0 || teach == NULL)
    {
        cout << "\nNo teachers available!\n";
        return;
    }

    cout << "\n========== TEACHERS ==========\n";
    for (int i = 0; i < count; i++)
    {
        cout << "ID: " << teach[i].teacherId << " | Name: " << teach[i].name<< " | Dept: " << teach[i].department<< " | Exp: " << teach[i].experience<< " | Course: " << teach[i].course << "\n";
    }
}

void removeRecordsOfStudent(int id)
{
    ifstream input("attendance.txt");
    if (input)
    {
        int count = 0;
        char line_att[250];
        Attendance a;
        input.getline(line_att, 250);
        while (!input.eof())
        {
        	input >> a.studentId;
            input.ignore();
            input >> a.teacherId;
            input.ignore();
            input.getline(a.date, 12, ',');
            input.getline(a.status, 8);
            count++;
        }
        Attendance *att;
        int i=0;
            att = new Attendance[count];
            input.seekg(0, ios::beg);
            input.getline(line_att, 250); 
            while (i<count)
            {
            	input >> att[i].studentId;
                input.ignore();
                input >> att[i].teacherId;
                input.ignore();
                input.getline(att[i].date, 12, ',');
                input.getline(att[i].status, 8);
                i++;
            }
        input.close();
        ofstream output("attendance.txt");
        output<<line_att<<endl;
        for (int j = 0; j < i; j++)
        {
            if (id != att[j].studentId)
            {
                output<<att[j].studentId<<","<<att[j].teacherId<<","<<att[j].date<<","<<att[j].status<<endl;
            }
        }
        output.close();

        delete[] att;
        att = NULL;
    }
    ifstream inmarks("marks.txt");
    if (inmarks)
    {
        int count = 0;
        char line_mark[250];
        MarkRecord m;

        inmarks.getline(line_mark, 250);
        while (!inmarks.eof())
        {
        	inmarks>>m.studentId;
            inmarks.ignore();
            inmarks.getline(m.subject, 10, ',');
            inmarks.getline(m.component, 12, ',');
            inmarks >> m.marks;
            count++;
        }

        MarkRecord *mark;
        int i = 0;

        if (count > 0)
        {
            mark = new MarkRecord[count];
            inmarks.seekg(0, ios::beg);
            inmarks.getline(line_mark, 250); 
            while (i < count)
            {
            	inmarks >> mark[i].studentId;
                inmarks.ignore();
                inmarks.getline(mark[i].subject, 10, ',');
                inmarks.getline(mark[i].component, 12, ',');
                inmarks >> mark[i].marks;
                i++;
            }
        }
        inmarks.close();
        ofstream outmarks("marks.txt");
        outmarks << line_mark << endl;
        for (int j = 0; j < i; j++)
        {
            if (id != mark[j].studentId)
            {
                outmarks << mark[j].studentId << "," << mark[j].subject << ","<< mark[j].component << "," << mark[j].marks << endl;
            }
        }
        outmarks.close();
        delete[] mark;
        mark = NULL;
    }
}
void markAttendance(Student *stud, int studentCount,
                    Teacher *teach, int teacherCount)
{
    Attendance a;
    bool found = false;
    cout << "\nEnter Student ID: ";
    cin >> a.studentId;

    if(findStudentById(stud, studentCount, a.studentId) == NULL)
    {
        cout << "\nStudent not found!\n";
        return;
    }
    cout << "Enter Teacher ID: ";
    cin >> a.teacherId;

    found = false;

    for(int i = 0; i < teacherCount; i++)
    {
        if(teach[i].teacherId == a.teacherId)
        {
            found = true;
            break;
        }
    }

    if(found == false)
    {
        cout << "\nTeacher not found!\n";
        return;
    }
    cout << "Enter Date (YYYY-MM-DD): ";
    cin >> a.date;

    if(strlen(a.date) != 10 ||
       a.date[4] != '-' || a.date[7] != '-')
    {
        cout << "\nInvalid date format!\n";
        return;
    }
    ifstream input("attendance.txt");

    Attendance b;

    if(input)
    {
        char header[100];

        if(input.peek() == 'S')
            input.getline(header, 100);

        while(input >> b.studentId)
        {
            input.ignore();
            input >> b.teacherId;
            input.ignore();
            input.getline(b.date, 12, ',');
            input.getline(b.status, 8);

            if(b.studentId == a.studentId &&
               b.teacherId == a.teacherId &&
               strcmp(b.date, a.date) == 0)
            {
                cout << "\nAttendance already recorded!\n";
                input.close();
                return;
            }
        }

        input.close();
    }
    cout << "Enter Status (Present/Absent): ";
    cin >> a.status;

    if(strcmp(a.status, "Present") != 0 &&
       strcmp(a.status, "Absent") != 0)
    {
        cout << "\nInvalid status!\n";
        return;
    }
    ofstream output("attendance.txt", ios::app);

    if(!output)
    {
        cout << "\nFile cannot be opened!\n";
        return;
    }

    ifstream test("attendance.txt");

    if(!test || test.peek() == EOF)
        output << "StudentID,TeacherID,Date,Status\n";

    test.close();

    output << a.studentId << ","
           << a.teacherId << ","
           << a.date << ","
           << a.status << endl;

    output.close();

    cout << "\nAttendance recorded successfully!\n";
}


void viewAttendance()
{
    ifstream input("attendance.txt");
    if (!input)
    {
        cout << "\nAttendance file not found!\n";
        return;
    }

    char first[100];
    if (input.peek() == 'S')
        input.getline(first, 100);

    Attendance a;
    int total = 0;

    cout << "\n========== ATTENDANCE ==========\n";
    while (input >> a.studentId)
    {
        input.ignore();
        input >> a.teacherId;
        input.ignore();
        input.getline(a.date, 12, ',');
        input.getline(a.status, 8);

        cout << "Student ID: " << a.studentId
             << " | Teacher ID: " << a.teacherId
             << " | Date: " << a.date
             << " | Status: " << a.status << "\n";
        total++;
    }

    input.close();
    if (total == 0)
        cout << "No attendance records available!\n";
}

int attendancePercent(int studentId, int teacherId)
{
    ifstream input("attendance.txt");
    if (!input) return 0;

    char first[100];
    if (input.peek() == 'S')
        input.getline(first, 100);

    Attendance a;
    int total = 0, present = 0;

    while (input >> a.studentId)
    {
        input.ignore();
        input >> a.teacherId;
        input.ignore();
        input.getline(a.date, 12, ',');
        input.getline(a.status, 8);

        if (a.studentId == studentId && a.teacherId == teacherId)
        {
            total++;
            if (strcmp(a.status, "Present") == 0)
                present++;
        }
    }

    input.close();
    if (total == 0) return 0;
    return (present * 100) / total;
}

void viewAttendanceSummary(Student *stud,int count)
{
    if(count==0)
    {
        cout<<"\nNo students available!\n";
        return ;
    }
    int studentId;
    cout<<"\nEnter Student ID: ";
    cin>>studentId;
    Student *s = findStudentById(stud, count, studentId);

    if(s==NULL)
    {
        cout << "\nStudent not found!\n";
        return ;
    }

    ifstream input("attendance.txt");
    if(!input)
    {
        cout<<"\nAttendance file not found!\n";
        return ;
    }

    Attendance a;
    char header[100];

    int total = 0;
    int present = 0;

    if(input.peek() =='S')
    {
        input.getline(header, 100);
    }
    while(input>>a.studentId)
    {
        input.ignore();
        input>>a.teacherId;
        input.ignore();
        input.getline(a.date, 12,',');
        input.getline(a.status, 8);

        if(a.studentId==studentId)
        {
            total++;

            if(strcmp(a.status,"Present")==0)
            {
                present++;
            }
        }
    }

    input.close();
    int percent=0;

    if(total>0)
    {
        percent=(present*100)/total;
    }
    else
    {
        percent=0;
    }

    cout << "\nATTENDANCE SUMMARY\n";

    cout<<"Student ID: "<<s->studentId<<endl;
    cout<<"Name: " <<s->name<<endl;
    cout<<"Present Classes: "<< present<<endl;
    cout<<"Total Classes: "<< total<<endl;
    cout<<"Attendance Percentage: "<<percent<<"%"<<endl;

    if(percent<75)
    {
        cout<<"Status: Short attendance\n";
    }
    else
    {
        cout<<"Status: Regular\n";
    }
}

void updateMarks(Student *stud, int studentCount,Teacher *teach, int teacherCount)
{
    int id;
    char subject[10];

    bool good = false;
    bool found = false;

    cout << "\nEnter Student ID: ";
    cin >> id;

    if(findStudentById(stud, studentCount, id) == NULL)
    {
        cout << "\nStudent not found!\n";
        return;
    }

    cout << "Enter Subject: ";
    cin >> subject;

    for(int i = 0; i < teacherCount; i++)
    {
        if(strcmp(teach[i].course, subject) == 0)
        {
            good = true;
            break;
        }
    }

    if(good == false)
    {
        cout << "\nSubject not found!\n";
        return;
    }

    ifstream input("marks.txt");

    if(!input)
    {
        cout << "\nMarks file not found!\n";
        return;
    }

    MarkRecord marksArray[500];
    MarkRecord m;

    char header[100];
    int count = 0;

    if(input.peek() == 'S')
        input.getline(header, 100);

    while(input >> m.studentId)
    {
        input.ignore();

        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');

        input >> m.marks;
        input.ignore(1000, '\n');

        if(count >= 500)
        {
            cout << "\nMarks record limit exceeded!\n";
            input.close();
            return;
        }

        marksArray[count] = m;

        if(m.studentId == id &&
           strcmp(m.subject, subject) == 0 &&
           strcmp(m.component, "Quiz1") == 0)
        {
            found = true;
        }

        count++;
    }

    input.close();

    if(found == false)
    {
        cout << "\nQuiz1 record not found!\n";
        return;
    }

    int newMarks;

    cout << "Enter New Quiz1 Marks (0-100): ";
    cin >> newMarks;

    while(cin.fail() || newMarks < 0 || newMarks > 100)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Enter marks between 0 and 100: ";
        cin >> newMarks;
    }


    for(int i = 0; i < count; i++)
    {
        if(marksArray[i].studentId == id &&
           strcmp(marksArray[i].subject, subject) == 0 &&
           strcmp(marksArray[i].component, "Quiz1") == 0)
        {
            marksArray[i].marks = newMarks;
        }
    }


    ofstream output("marks.txt");

    if(!output)
    {
        cout << "\nFile error!\n";
        return;
    }

    output << "StudentID,Subject,Component,Marks\n";

    for(int i = 0; i < count; i++)
    {
        output << marksArray[i].studentId << ","
               << marksArray[i].subject << ","
               << marksArray[i].component << ","
               << marksArray[i].marks << endl;
    }

    output.close();

    cout << "\nMarks updated successfully!\n";
}

void deleteMarks()
{
    int id;
    char subject[10];
    char component[12];

    cout << "\nEnter Student ID: ";
    cin >> id;

    cout << "Enter Subject: ";
    cin >> subject;

    cout << "Enter Component (Quiz1/Quiz2/Final): ";
    cin >> component;

    ifstream input("marks.txt");

    if(!input)
    {
        cout << "\nMarks file opening failed!\n";
        return;
    }

    MarkRecord marksArray[500];
    MarkRecord m;

    char header[100];
    int count = 0;
    bool found = false;

    if(input.peek() == 'S')
        input.getline(header, 100);

    while(input >> m.studentId)
    {
        input.ignore();

        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');

        input >> m.marks;
        input.ignore();

        if(m.studentId == id &&
           strcmp(m.subject, subject) == 0 &&
           strcmp(m.component, component) == 0)
        {
            found = true;
        }
        else
        {
            if(count >= 500)
            {
                cout << "\nMarks record limit exceeded!\n";
                input.close();
                return;
            }

            marksArray[count] = m;
            count++;
        }
    }

    input.close();

    if(found == false)
    {
        cout << "\nMarks record not found!\n";
        return;
    }

    ofstream output("marks.txt");

    if(!output)
    {
        cout << "\nFile opening failed!\n";
        return;
    }

    output << "StudentID,Subject,Component,Marks\n";

    for(int i = 0; i < count; i++)
    {
        output << marksArray[i].studentId << ","
               << marksArray[i].subject << ","
               << marksArray[i].component << ","
               << marksArray[i].marks << endl;
    }

    output.close();

    cout << "\nMarks deleted successfully!\n";
}

void searchStudentByIdOrName(Student *stud, int count)
{
    int option;
    cout << "\nSearch Student by:\n1. ID\n2. Exact Name\nEnter choice: ";
    cin >> option;
    if (option == 1)
    {
        int id;
        cout << "Enter Student ID: ";
        cin >> id;
        Student *found = findStudentById(stud, count, id);
        if (found != NULL)
        {
            cout << "\nStudent Found!\n";
            cout << "ID: " << found->studentId<< "\nName: " << found->name<< "\nAge: " << found->age<< "\nGender: " << found->gender<< "\nContact: " << found->contact << "\n";
        }
        else
            cout << "\nStudent not found!\n";
    }
    else if (option == 2)
    {
        char targetName[40];
        cout << "Enter Exact Student Name: ";
        cin.getline(targetName, 40);
        bool foundany = false;
        for (int i = 0; i < count; i++)
        {
            Student *ptr = stud + i;
            if (strcmp(ptr->name, targetName) == 0)
            {
                foundany = true;
                cout << "\nStudent Found!\n";
                cout << "ID: " << ptr->studentId<< "\nName: " << ptr->name<< "\nAge: " << ptr->age<< "\nGender: " << ptr->gender<< "\nContact: " << ptr->contact << "\n";
            }
        }

        if (!foundany)
            cout << "\nNo student with that exact name found!\n";
    }
    else
        cout << "\nInvalid search option!\n";
}

void searchTeacherByDepartment(Teacher *teach, int count)
{
    char dept[30];
    cout << "\nEnter Department Name: ";
    cin.getline(dept, 30);
    bool foundany = false;
    for (int i = 0; i < count; i++)
    {
        Teacher *ptr = teach + i;
        if (strcmp(ptr->department, dept) == 0)
        {
            foundany = true;
            cout << "\nTeacher ID: " << ptr->teacherId<< "\nName: " << ptr->name << "\nDepartment: " << ptr->department<< "\nExperience: " << ptr->experience<< "\nCourse: " << ptr->course << "\n";
        }
    }

    if (!foundany)
        cout << "\nNo teachers found in this department!\n";
}

void sortTeachersByExperience(Teacher *teach, int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            Teacher *a = teach + j;
            Teacher *b = teach + j + 1;
            if (a->experience < b->experience)
            {
                Teacher temp = *a;
                *a = *b;
                *b = temp;
            }
        }
    }

    cout << "\nTeachers sorted by experience (highest first)!\n";
}

void quizStatsBySubject()
{
    char subject[10], component[12];
    cout << "\nEnter Subject: ";
    cin >> subject;
    cout << "Enter Component: ";
    cin >> component;

    ifstream input("marks.txt");
    if (!input)
    {
        cout << "\nCannot open marks.txt\n";
        return;
    }

    char line[100];
    if (input.peek() == 'S')
        input.getline(line, 100);

    MarkRecord m;
    int total = 0, sum = 0, high = 0, low = 0;

    while (input >> m.studentId)
    {
        input.ignore();
        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');
        input >> m.marks;
        input.ignore(1000, '\n');

        if (strcmp(m.subject, subject) == 0 && strcmp(m.component, component) == 0)
        {
            if (total == 0)
            {
                high = m.marks;
                low = m.marks;
            }
            else
            {
                if (m.marks > high) high = m.marks;
                if (m.marks < low) low = m.marks;
            }
            sum = sum + m.marks;
            total++;
        }
    }
    input.close();

    if (total == 0)
    {
        cout << "\nNo matching records found.\n";
        return;
    }

    float avg = (float)sum / total;
    cout << "\nTotal: " << total;
    cout << "\nAverage: " << avg;
    cout << "\nHighest: " << high;
    cout << "\nLowest: " << low << endl;
}
void topThreeStudents(Student *stud, int studCount)
{
    if (studCount == 0 || stud == NULL)
    {
        cout << "\nNo students found.\n";
        return;
    }

    ifstream fin("marks.txt");
    if (!fin)
    {
        cout << "\nCould not open marks.txt\n";
        return;
    }

    int *sumArr = new int[studCount];
    int *posArr = new int[studCount];

    for (int k = 0; k < studCount; k++)
    {
        sumArr[k] = 0;
        posArr[k] = k;
    }

    char skipLine[100];
    if (fin.peek() == 'S')
        fin.getline(skipLine, 100);

    MarkRecord rec;
    while (fin >> rec.studentId)
    {
        fin.ignore();
        fin.getline(rec.subject, 10, ',');
        fin.getline(rec.component, 12, ',');
        fin.ignore();
        fin >> rec.marks;
        fin.ignore(1000, '\n');

        for (int p = 0; p < studCount; p++)
        {
            if (stud[p].studentId == rec.studentId)
            {
                sumArr[p] = sumArr[p] + rec.marks;
                break;
            }
        }
    }
    fin.close();

    for (int a = 0; a < studCount - 1; a++)
    {
        for (int b = 0; b < studCount - a - 1; b++)
        {
            if (sumArr[posArr[b]] < sumArr[posArr[b + 1]])
            {
                int swapVal = posArr[b];
                posArr[b] = posArr[b + 1];
                posArr[b + 1] = swapVal;
            }
        }
    }

    cout << "\n--- Top Students ---\n";
    int n = 3;
    if (studCount < 3)
        n = studCount;

    for (int x = 0; x < n; x++)
    {
        int sIdx = posArr[x];
        cout << x + 1 << ") ID: " << stud[sIdx].studentId
             << " | Name: " << stud[sIdx].name
             << " | Marks: " << sumArr[sIdx];
        if (x == 0)
            cout << " (1st)";
        cout << endl;
    }

    delete[] sumArr;
    delete[] posArr;
}
void viewMarks(Student *stud, int count)
{
    int sid;
    cout << "\nEnter Student ID: ";
    cin >> sid;

    Student *ptr = findStudentById(stud, count, sid);
    if (ptr == NULL)
    {
        cout << "\nStudent not found.\n";
        return;
    }

    ifstream fin("marks.txt");
    if (!fin)
    {
        cout << "\nCould not open marks.txt\n";
        return;
    }

    char skip[100];
    if (fin.peek() == 'S')
        fin.getline(skip, 100);

    MarkRecord rec;
    int sum = 0, cnt = 0;

    cout << "\nMarks for " << ptr->name << ":\n";
    while (fin >> rec.studentId)
    {
        fin.ignore();
        fin.getline(rec.subject, 10, ',');
        fin.getline(rec.component, 12, ',');
        fin >> rec.marks;
        fin.ignore(1000, '\n');

        if (rec.studentId == sid)
        {
            cout << rec.subject << " - " << rec.component << ": " << rec.marks << endl;
            sum += rec.marks;
            cnt++;
        }
    }
    fin.close();

    if (cnt == 0)
        cout << "No marks found.\n";
    else
        cout << "Total: " << sum << endl;
}




