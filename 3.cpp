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
    if (!adminLogin()) return 0;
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
        cout << "\nUniversity Management System\n";
        cout << "1. Student Management\n";
        cout << "2. Teacher Management\n";
        cout << "3. Attendance Management\n";
        cout << "4. Marks Management\n";
        cout << "5. Search Student\n";
        cout << "6. Search Teacher by Department\n";
        cout << "7. Sort Teachers by Experience\n";
        cout << "8. Top 3 Students\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice))
        {
            choice = 0;
            cout << "\nInvalid input.\n";
            continue;
        }
        if (choice == 1)
        {
            int subChoice = 0;
            cout << "\nStudent Management\n";
            cout << "1. Add Student\n";
            cout << "2. Update Student\n";
            cout << "3. Delete Student\n";
            cout << "4. View Students\n";
            cout << "Enter choice: ";
            if (!(cin >> subChoice))
            {
                cout << "\nInvalid choice.\n";
            }
            else if (subChoice == 1) addStudent(stud, studentCount);
            else if (subChoice == 2) updateStudent(stud, studentCount);
            else if (subChoice == 3) deleteStudent(stud, studentCount);
            else if (subChoice == 4) viewStudents(stud, studentCount);
            else cout << "\nInvalid choice.\n";
        }
        else if (choice == 2)
        {
            int subChoice = 0;
            cout << "\nTeacher Management\n";
            cout << "1. Add Teacher\n";
            cout << "2. Update Teacher\n";
            cout << "3. Delete Teacher\n";
            cout << "4. View Teachers\n";
            cout << "Enter choice: ";
            if (!(cin >> subChoice))
            {
                cout << "\nInvalid choice.\n";
            }
            else if (subChoice == 1) addTeacher(teach, teacherCount);
            else if (subChoice == 2) updateTeacher(teach, teacherCount);
            else if (subChoice == 3) deleteTeacher(teach, teacherCount);
            else if (subChoice == 4) viewTeachers(teach, teacherCount);
            else cout << "\nInvalid choice.\n";
        }
        else if (choice == 3)
        {
            int subChoice = 0;
            cout << "\nAttendance Management\n";
            cout << "1. Mark Attendance\n";
            cout << "2. View All Attendance\n";
            cout << "3. Student Attendance Summary\n";
            cout << "4. Class Attendance Percentage\n";
            cout << "Enter choice: ";
            if (!(cin >> subChoice))
            {
                cout << "\nInvalid choice.\n";
            }
            else if (subChoice == 1) markAttendance(stud, studentCount, teach, teacherCount);
            else if (subChoice == 2) viewAttendance();
            else if (subChoice == 3) viewAttendanceSummary(stud, studentCount);
            else if (subChoice == 4)
            {
                int sid, tid;
                cout << "Enter Student ID: ";
                cin >> sid;
                if (cin.fail())
                {
                    cout << "\nInvalid ID.\n";
                }
                else
                {
                    cout << "Enter Teacher ID: ";
                    cin >> tid;
                    if (cin.fail())
                    {
                        cout << "\nInvalid ID.\n";
                    }
                    else cout << "Attendance Percentage: " << attendancePercent(sid, tid) << "%\n";
                }
            }
            else cout << "\nInvalid choice.\n";
        }
        else if (choice == 4)
        {
            int subChoice = 0;
            cout << "\nMarks Management\n";
            cout << "1. View Student Marks Sheet\n";
            cout << "2. Update Marks\n";
            cout << "3. Delete Marks\n";
            cout << "4. Quiz Stats by Subject\n";
            cout << "Enter choice: ";
            if (!(cin >> subChoice))
            {
                cout << "\nInvalid choice.\n";
            }
            else if (subChoice == 1) viewMarks(stud, studentCount);
            else if (subChoice == 2) updateMarks(stud, studentCount, teach, teacherCount);
            else if (subChoice == 3) deleteMarks();
            else if (subChoice == 4) quizStatsBySubject();
            else cout << "\nInvalid choice.\n";
        }
        else if (choice == 5) searchStudentByIdOrName(stud, studentCount);
        else if (choice == 6) searchTeacherByDepartment(teach, teacherCount);
        else if (choice == 7)
        {
            sortTeachersByExperience(teach, teacherCount);
            viewTeachers(teach, teacherCount);
        }
        else if (choice == 8) topThreeStudents(stud, studentCount);
        else if (choice == 9) cout << "\nExiting...\n";
        else cout << "\nInvalid choice.\n";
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
            cout << "\nLogin Successful.\n";
            return true;
        }
        attempts++;
        cout << "\nIncorrect Password.\n";
    }
    cout << "\nAccess Denied.\n";
    return false;
}

void cleanStudents()
{
    ifstream input("students.txt");
    ofstream output("temp.txt");
    if (!input || !output)
    {
        cout << "Student file opening failed\n";
        return;
    }

    Student s;
    int valid = 0, invalid = 0;
    while (input >> s.studentId)
    {
        input.ignore();
        input.getline(s.name, 40, ',');
        input >> s.age;
        input.ignore();
        input.getline(s.gender, 8, ',');
        input.getline(s.contact, 12);

        if (input && s.studentId > 0 && strlen(s.name) > 0 && s.age >= 16 && s.age <= 40 &&
            (strcmp(s.gender, "Male") == 0 || strcmp(s.gender, "Female") == 0) &&
            strlen(s.contact) == 11 && s.contact[0] == '0' && s.contact[1] == '3')
        {
            int correct = 1;
            for (int i = 0; i < 11; i++)
            {
                if (s.contact[i] < '0' || s.contact[i] > '9') correct = 0;
            }
            if (correct == 1)
            {
                output << s.studentId << "," << s.name << "," << s.age << "," << s.gender << "," << s.contact << "\n";
                valid++;
            }
            else invalid++;
        }
        else invalid++;
    }

    input.close();
    output.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");
    cout << "\nStudent File Cleaning Completed\nValid Records: " << valid << "\nInvalid Records: " << invalid << "\n";
}

void cleanTeachers()
{
    ifstream input("teachers.txt");
    ofstream output("temp.txt");
    if (!input || !output)
    {
        cout << "Teacher file opening failed.\n";
        return;
    }

    Teacher t;
    int valid = 0, invalid = 0;
    while (input >> t.teacherId)
    {
        input.ignore();
        input.getline(t.name, 40, ',');
        input.getline(t.department, 30, ',');
        input >> t.experience;
        input.ignore();
        input.getline(t.course, 30);

        if (input && t.teacherId > 0 && strlen(t.name) > 0 && strlen(t.department) > 0 &&
            t.experience >= 0 && t.experience <= 45 && strlen(t.course) > 0)
        {
            output << t.teacherId << "," << t.name << "," << t.department << "," << t.experience << "," << t.course << "\n";
            valid++;
        }
        else invalid++;
    }

    input.close();
    output.close();
    remove("teachers.txt");
    rename("temp.txt", "teachers.txt");
    cout << "\nTeacher File Cleaning Completed\nValid Records: " << valid << "\nInvalid Records: " << invalid << "\n";
}

void cleanAttendance()
{
    ifstream input("attendance.txt");
    ofstream output("temp.txt");
    if (!input || !output)
    {
        cout << "Attendance file opening failed.\n";
        return;
    }

    string header;
    getline(input, header);
    output << "StudentID,TeacherID,Date,Status\n";

    Attendance a;
    int valid = 0, invalid = 0;
    while (input >> a.studentId)
    {
        input.ignore();
        input >> a.teacherId;
        input.ignore();
        input.getline(a.date, 12, ',');
        input.getline(a.status, 8);

        if (input && a.studentId > 0 && a.teacherId > 0 && strlen(a.date) == 10 &&
            (strcmp(a.status, "Present") == 0 || strcmp(a.status, "Absent") == 0))
        {
            output << a.studentId << "," << a.teacherId << "," << a.date << "," << a.status << "\n";
            valid++;
        }
        else invalid++;
    }

    input.close();
    output.close();
    remove("attendance.txt");
    rename("temp.txt", "attendance.txt");
    cout << "\nAttendance File Cleaning Completed\nValid Records: " << valid << "\nInvalid Records: " << invalid << "\n";
}

void cleanMarks()
{
    ifstream input("marks.txt");
    ofstream output("temp.txt");
    if (!input || !output)
    {
        cout << "Marks file opening failed.\n";
        return;
    }

    char header[100];
    input.getline(header, 100);
    output << "StudentID,Subject,Component,Marks\n";

    MarkRecord m;
    int valid = 0, invalid = 0;
    while (input >> m.studentId)
    {
        input.ignore();
        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');
        input >> m.marks;

        if (input && m.studentId > 0 && strlen(m.subject) > 0 && strlen(m.component) > 0 &&
            m.marks >= 0 && m.marks <= 100)
        {
            output << m.studentId << "," << m.subject << "," << m.component << "," << m.marks << "\n";
            valid++;
        }
        else invalid++;
    }

    input.close();
    output.close();
    remove("marks.txt");
    rename("temp.txt", "marks.txt");
    cout << "\nMarks File Cleaning Completed\nValid Records: " << valid << "\nInvalid Records: " << invalid << "\n";
}

Student* loadStudents(int &count)
{
    count = 0;
    ifstream input("students.txt");
    if (!input)
    {
        cout << "\nFile opening fail.\n";
        return NULL;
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
    Student *data = new Student[count];
    int idx = 0;
    while (idx < count)
    {
        input >> data[idx].studentId;
        input.ignore();
        input.getline(data[idx].name, 40, ',');
        input >> data[idx].age;
        input.ignore();
        input.getline(data[idx].gender, 8, ',');
        input.getline(data[idx].contact, 12);
        idx++;
    }
    input.close();
    count = idx;
    return data;
}

Teacher* loadTeachers(int &count)
{
    count = 0;
    ifstream input("teachers.txt");
    if (!input)
    {
        cout << "\nFile opening fail.\n";
        return NULL;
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
    Teacher *list = new Teacher[count];
    int idx = 0;
    while (idx < count)
    {
        input >> list[idx].teacherId;
        input.ignore();
        input.getline(list[idx].name, 40, ',');
        input.getline(list[idx].department, 30, ',');
        input >> list[idx].experience;
        input.ignore();
        input.getline(list[idx].course, 30);
        idx++;
    }
    input.close();
    count = idx;
    return list;
}

void saveStudents(Student *stud, int count)
{
    ofstream output("students.txt");
    for (int i = 0; i < count; i++)
    {
        output << stud[i].studentId << "," << stud[i].name << "," << stud[i].age << "," << stud[i].gender << "," << stud[i].contact << "\n";
    }
}

void saveTeachers(Teacher *teach, int count)
{
    ofstream output("teachers.txt");
    for (int i = 0; i < count; i++)
    {
        output << teach[i].teacherId << "," << teach[i].name << "," << teach[i].department << "," << teach[i].experience << "," << teach[i].course << "\n";
    }
}

void addStudent(Student *&stud, int &count)
{
    Student s;
    cout << "\nEnter Student ID: ";
    cin >> s.studentId;
    cin.ignore(1000, '\n');
    cout << "Enter Student Name: ";
    cin.getline(s.name, 40);
    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore(1000, '\n');
    cout << "Enter Gender: ";
    cin.getline(s.gender, 8);
    cout << "Enter Contact: ";
    cin.getline(s.contact, 12);

    Student *temp = new Student[count + 1];
    for (int i = 0; i < count; i++) temp[i] = stud[i];
    temp[count] = s;
    delete[] stud;
    stud = temp;
    count++;
    saveStudents(stud, count);
    cout << "\nStudent added.\n";
}

void updateStudent(Student *stud, int count)
{
    int id;
    cout << "\nEnter Student ID to update: ";
    cin >> id;
    Student *s = findStudentById(stud, count, id);
    if (s == NULL)
    {
        cout << "\nStudent not found.\n";
        return;
    }

    cin.ignore(1000, '\n');
    cout << "Enter New Name: ";
    cin.getline(s->name, 40);
    cout << "Enter New Age: ";
    cin >> s->age;
    cin.ignore(1000, '\n');
    cout << "Enter New Gender: ";
    cin.getline(s->gender, 8);
    cout << "Enter New Contact: ";
    cin.getline(s->contact, 12);
    saveStudents(stud, count);
    cout << "\nStudent updated.\n";
}

void deleteStudent(Student *&stud, int &count)
{
    int id;
    cout << "\nEnter Student ID to delete: ";
    cin >> id;
    int pos = -1;
    for (int i = 0; i < count; i++)
    {
        if (stud[i].studentId == id)
        {
            pos = i;
            break;
        }
    }
    if (pos == -1)
    {
        cout << "\nStudent not found.\n";
        return;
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

void viewStudents(Student *stud, int count)
{
    cout << "\nStudents\n";
    for (int i = 0; i < count; i++)
    {
        cout << "ID: " << stud[i].studentId << " Name: " << stud[i].name << " Age: " << stud[i].age << " Gender: " << stud[i].gender << " Contact: " << stud[i].contact << "\n";
    }
}

Student* findStudentById(Student *stud, int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (stud[i].studentId == id) return &stud[i];
    }
    return NULL;
}

void addTeacher(Teacher *&teach, int &count)
{
    Teacher t;
    cout << "\nEnter Teacher ID: ";
    cin >> t.teacherId;
    for (int i = 0; i < count; i++)
    {
        if (teach[i].teacherId == t.teacherId)
        {
            cout << "\nTeacher ID already exists.\n";
            return;
        }
    }

    cin.ignore(1000, '\n');
    cout << "Enter Name: ";
    cin.getline(t.name, 40);
    cout << "Enter Department: ";
    cin.getline(t.department, 30);
    cout << "Enter Experience: ";
    cin >> t.experience;
    cin.ignore(1000, '\n');
    cout << "Enter Course: ";
    cin.getline(t.course, 30);

    Teacher *temp = new Teacher[count + 1];
    for (int i = 0; i < count; i++) temp[i] = teach[i];
    temp[count] = t;
    delete[] teach;
    teach = temp;
    count++;
    saveTeachers(teach, count);
    cout << "\nTeacher added.\n";
}

void updateTeacher(Teacher *teach, int count)
{
    int id, position = -1;
    cout << "\nEnter Teacher ID to update: ";
    cin >> id;
    for (int i = 0; i < count; i++)
    {
        if (teach[i].teacherId == id)
        {
            position = i;
            break;
        }
    }
    if (position == -1)
    {
        cout << "\nTeacher not found.\n";
        return;
    }

    cin.ignore(1000, '\n');
    cout << "Enter New Name: ";
    cin.getline(teach[position].name, 40);
    cout << "Enter New Department: ";
    cin.getline(teach[position].department, 30);
    cout << "Enter New Experience: ";
    cin >> teach[position].experience;
    cin.ignore(1000, '\n');
    cout << "Enter New Course: ";
    cin.getline(teach[position].course, 30);
    saveTeachers(teach, count);
    cout << "\nTeacher updated.\n";
}

void deleteTeacher(Teacher *&teach, int &count)
{
    int id, position = -1;
    cout << "\nEnter Teacher ID to delete: ";
    cin >> id;
    for (int i = 0; i < count; i++)
    {
        if (teach[i].teacherId == id)
        {
            position = i;
            break;
        }
    }
    if (position == -1)
    {
        cout << "\nTeacher not found.\n";
        return;
    }

    Teacher *temp = NULL;
    if (count > 1)
    {
        temp = new Teacher[count - 1];
        int j = 0;
        for (int i = 0; i < count; i++)
        {
            if (i != position)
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
    cout << "\nTeacher deleted.\n";
}

void viewTeachers(Teacher *teach, int count)
{
    if (count == 0 || teach == NULL)
    {
        cout << "\nNo teachers available.\n";
        return;
    }
    cout << "\nTeachers\n";
    for (int i = 0; i < count; i++)
    {
        cout << "ID: " << teach[i].teacherId << " | Name: " << teach[i].name << " | Dept: " << teach[i].department << " | Exp: " << teach[i].experience << " | Course: " << teach[i].course << "\n";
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

        Attendance *att = NULL;
        int i = 0;
        if (count > 0)
        {
            att = new Attendance[count];
            input.clear();
            input.seekg(0, ios::beg);
            input.getline(line_att, 250);
            while (i < count)
            {
                input >> att[i].studentId;
                input.ignore();
                input >> att[i].teacherId;
                input.ignore();
                input.getline(att[i].date, 12, ',');
                input.getline(att[i].status, 8);
                i++;
            }
        }
        input.close();

        ofstream output("attendance.txt");
        output << line_att << "\n";
        for (int j = 0; j < i; j++)
        {
            if (id != att[j].studentId)
            {
                output << att[j].studentId << "," << att[j].teacherId << "," << att[j].date << "," << att[j].status << "\n";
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
            inmarks >> m.studentId;
            inmarks.ignore();
            inmarks.getline(m.subject, 10, ',');
            inmarks.getline(m.component, 12, ',');
            inmarks >> m.marks;
            count++;
        }

        MarkRecord *mark = NULL;
        int i = 0;
        if (count > 0)
        {
            mark = new MarkRecord[count];
            inmarks.clear();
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
        outmarks << line_mark << "\n";
        for (int j = 0; j < i; j++)
        {
            if (id != mark[j].studentId)
            {
                outmarks << mark[j].studentId << "," << mark[j].subject << "," << mark[j].component << "," << mark[j].marks << "\n";
            }
        }
        outmarks.close();
        delete[] mark;
        mark = NULL;
    }
}

void markAttendance(Student *stud, int studentCount, Teacher *teach, int teacherCount)
{
    Attendance a;
    bool found = false;
    cout << "\nEnter Student ID: ";
    cin >> a.studentId;
    if (findStudentById(stud, studentCount, a.studentId) == NULL)
    {
        cout << "\nStudent not found.\n";
        return;
    }

    cout << "Enter Teacher ID: ";
    cin >> a.teacherId;
    for (int i = 0; i < teacherCount; i++)
    {
        if (teach[i].teacherId == a.teacherId)
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout << "\nTeacher not found.\n";
        return;
    }

    cout << "Enter Date (YYYY-MM-DD): ";
    cin >> a.date;
    if (strlen(a.date) != 10 || a.date[4] != '-' || a.date[7] != '-')
    {
        cout << "\nInvalid date format.\n";
        return;
    }

    ifstream input("attendance.txt");
    Attendance b;
    if (input)
    {
        char header[100];
        if (input.peek() == 'S') input.getline(header, 100);
        while (input >> b.studentId)
        {
            input.ignore();
            input >> b.teacherId;
            input.ignore();
            input.getline(b.date, 12, ',');
            input.getline(b.status, 8);
            if (b.studentId == a.studentId && b.teacherId == a.teacherId && strcmp(b.date, a.date) == 0)
            {
                cout << "\nAttendance already recorded.\n";
                input.close();
                return;
            }
        }
        input.close();
    }

    cout << "Enter Status (Present/Absent): ";
    cin >> a.status;
    if (strcmp(a.status, "Present") != 0 && strcmp(a.status, "Absent") != 0)
    {
        cout << "\nInvalid status.\n";
        return;
    }

    ofstream output("attendance.txt", ios::app);
    if (!output)
    {
        cout << "\nFile cannot be opened.\n";
        return;
    }
    ifstream test("attendance.txt");
    if (!test || test.peek() == EOF) output << "StudentID,TeacherID,Date,Status\n";
    test.close();

    output << a.studentId << "," << a.teacherId << "," << a.date << "," << a.status << "\n";
    output.close();
    cout << "\nAttendance recorded.\n";
}

void viewAttendance()
{
    ifstream input("attendance.txt");
    if (!input)
    {
        cout << "\nAttendance file not found.\n";
        return;
    }
    char first[100];
    if (input.peek() == 'S') input.getline(first, 100);
    Attendance a;
    int total = 0;
    cout << "\nAttendance\n";
    while (input >> a.studentId)
    {
        input.ignore();
        input >> a.teacherId;
        input.ignore();
        input.getline(a.date, 12, ',');
        input.getline(a.status, 8);
        cout << "Student ID: " << a.studentId << " | Teacher ID: " << a.teacherId << " | Date: " << a.date << " | Status: " << a.status << "\n";
        total++;
    }
    input.close();
    if (total == 0) cout << "No attendance records available.\n";
}

int attendancePercent(int studentId, int teacherId)
{
    ifstream input("attendance.txt");
    if (!input) return 0;
    char first[100];
    if (input.peek() == 'S') input.getline(first, 100);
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
            if (strcmp(a.status, "Present") == 0) present++;
        }
    }
    input.close();
    if (total == 0) return 0;
    return (present * 100) / total;
}

void viewAttendanceSummary(Student *stud, int count)
{
    if (count == 0)
    {
        cout << "\nNo students available.\n";
        return;
    }
    int studentId;
    cout << "\nEnter Student ID: ";
    cin >> studentId;
    Student *s = findStudentById(stud, count, studentId);
    if (s == NULL)
    {
        cout << "\nStudent not found.\n";
        return;
    }

    ifstream input("attendance.txt");
    if (!input)
    {
        cout << "\nAttendance file not found.\n";
        return;
    }
    Attendance a;
    char header[100];
    int total = 0, present = 0;
    if (input.peek() == 'S') input.getline(header, 100);
    while (input >> a.studentId)
    {
        input.ignore();
        input >> a.teacherId;
        input.ignore();
        input.getline(a.date, 12, ',');
        input.getline(a.status, 8);
        if (a.studentId == studentId)
        {
            total++;
            if (strcmp(a.status, "Present") == 0) present++;
        }
    }
    input.close();

    int percent = (total > 0) ? (present * 100) / total : 0;
    cout << "\nAttendance Summary\nStudent ID: " << s->studentId << "\nName: " << s->name << "\nPresent Classes: " << present << "\nTotal Classes: " << total << "\nAttendance Percentage: " << percent << "%\n";
    if (percent < 75) cout << "Status: Short attendance\n";
    else cout << "Status: Regular\n";
}

void updateMarks(Student *stud, int studentCount, Teacher *teach, int teacherCount)
{
    int id;
    char subject[10];
    bool good = false, found = false;
    cout << "\nEnter Student ID: ";
    cin >> id;
    if (findStudentById(stud, studentCount, id) == NULL)
    {
        cout << "\nStudent not found.\n";
        return;
    }
    cout << "Enter Subject: ";
    cin >> subject;
    for (int i = 0; i < teacherCount; i++)
    {
        if (strcmp(teach[i].course, subject) == 0)
        {
            good = true;
            break;
        }
    }
    if (!good)
    {
        cout << "\nSubject not found.\n";
        return;
    }

    ifstream input("marks.txt");
    if (!input)
    {
        cout << "\nMarks file not found.\n";
        return;
    }
    MarkRecord marksArray[500], m;
    char header[100];
    int count = 0;
    if (input.peek() == 'S') input.getline(header, 100);
    while (input >> m.studentId)
    {
        input.ignore();
        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');
        input >> m.marks;
        input.ignore(1000, '\n');
        if (count >= 500)
        {
            cout << "\nMarks record limit exceeded.\n";
            input.close();
            return;
        }
        marksArray[count] = m;
        if (m.studentId == id && strcmp(m.subject, subject) == 0 && strcmp(m.component, "Quiz1") == 0) found = true;
        count++;
    }
    input.close();
    if (!found)
    {
        cout << "\nQuiz1 record not found.\n";
        return;
    }

    int newMarks;
    cout << "Enter New Quiz1 Marks (0-100): ";
    cin >> newMarks;
    while (cin.fail() || newMarks < 0 || newMarks > 100)
    {
        cout << "Enter marks between 0 and 100: ";
        cin >> newMarks;
    }

    for (int i = 0; i < count; i++)
    {
        if (marksArray[i].studentId == id && strcmp(marksArray[i].subject, subject) == 0 && strcmp(marksArray[i].component, "Quiz1") == 0)
        {
            marksArray[i].marks = newMarks;
        }
    }

    ofstream output("marks.txt");
    if (!output)
    {
        cout << "\nFile error.\n";
        return;
    }
    output << "StudentID,Subject,Component,Marks\n";
    for (int i = 0; i < count; i++)
    {
        output << marksArray[i].studentId << "," << marksArray[i].subject << "," << marksArray[i].component << "," << marksArray[i].marks << "\n";
    }
    output.close();
    cout << "\nMarks updated.\n";
}

void deleteMarks()
{
    int id;
    char subject[10], component[12];
    cout << "\nEnter Student ID: ";
    cin >> id;
    cout << "Enter Subject: ";
    cin >> subject;
    cout << "Enter Component (Quiz1/Quiz2/Final): ";
    cin >> component;

    ifstream input("marks.txt");
    if (!input)
    {
        cout << "\nMarks file opening failed.\n";
        return;
    }
    MarkRecord marksArray[500], m;
    char header[100];
    int count = 0;
    bool found = false;
    if (input.peek() == 'S') input.getline(header, 100);
    while (input >> m.studentId)
    {
        input.ignore();
        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');
        input >> m.marks;
        input.ignore();
        if (m.studentId == id && strcmp(m.subject, subject) == 0 && strcmp(m.component, component) == 0) found = true;
        else
        {
            if (count >= 500)
            {
                cout << "\nMarks record limit exceeded.\n";
                input.close();
                return;
            }
            marksArray[count] = m;
            count++;
        }
    }
    input.close();
    if (!found)
    {
        cout << "\nMarks record not found.\n";
        return;
    }

    ofstream output("marks.txt");
    if (!output)
    {
        cout << "\nFile opening failed.\n";
        return;
    }
    output << "StudentID,Subject,Component,Marks\n";
    for (int i = 0; i < count; i++)
    {
        output << marksArray[i].studentId << "," << marksArray[i].subject << "," << marksArray[i].component << "," << marksArray[i].marks << "\n";
    }
    output.close();
    cout << "\nMarks deleted.\n";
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
            cout << "\nStudent Found\nID: " << found->studentId << "\nName: " << found->name << "\nAge: " << found->age << "\nGender: " << found->gender << "\nContact: " << found->contact << "\n";
        }
        else cout << "\nStudent not found.\n";
    }
    else if (option == 2)
    {
        char targetName[40];
        cin.ignore(1000, '\n');
        cout << "Enter Exact Student Name: ";
        cin.getline(targetName, 40);
        bool foundany = false;
        for (int i = 0; i < count; i++)
        {
            Student *ptr = stud + i;
            if (strcmp(ptr->name, targetName) == 0)
            {
                foundany = true;
                cout << "\nStudent Found\nID: " << ptr->studentId << "\nName: " << ptr->name << "\nAge: " << ptr->age << "\nGender: " << ptr->gender << "\nContact: " << ptr->contact << "\n";
            }
        }
        if (!foundany) cout << "\nNo student with that exact name found.\n";
    }
    else cout << "\nInvalid search option.\n";
}

void searchTeacherByDepartment(Teacher *teach, int count)
{
    char dept[30];
    cout << "\nEnter Department Name: ";
    cin >> dept;
    bool foundany = false;
    for (int i = 0; i < count; i++)
    {
        Teacher *ptr = teach + i;
        if (strcmp(ptr->department, dept) == 0)
        {
            foundany = true;
            cout << "\nTeacher ID: " << ptr->teacherId << "\nName: " << ptr->name << "\nDepartment: " << ptr->department << "\nExperience: " << ptr->experience << "\nCourse: " << ptr->course << "\n";
        }
    }
    if (!foundany) cout << "\nNo teachers found in this department.\n";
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
    cout << "\nTeachers sorted by experience.\n";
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
    if (input.peek() == 'S') input.getline(line, 100);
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
    cout << "\nTotal: " << total << "\nAverage: " << avg << "\nHighest: " << high << "\nLowest: " << low << "\n";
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
    if (fin.peek() == 'S') fin.getline(skipLine, 100);
    MarkRecord rec;
    while (fin >> rec.studentId)
    {
        fin.ignore();
        fin.getline(rec.subject, 10, ',');
        fin.getline(rec.component, 12, ',');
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

    cout << "\nTop Students\n";
    int n = 3;
    if (studCount < 3) n = studCount;
    for (int x = 0; x < n; x++)
    {
        int sIdx = posArr[x];
        cout << x + 1 << ") ID: " << stud[sIdx].studentId << " | Name: " << stud[sIdx].name << " | Marks: " << sumArr[sIdx];
        if (x == 0) cout << " (1st)";
        cout << "\n";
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
    if (fin.peek() == 'S') fin.getline(skip, 100);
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
            cout << rec.subject << " - " << rec.component << ": " << rec.marks << "\n";
            sum += rec.marks;
            cnt++;
        }
    }
    fin.close();

    if (cnt == 0) cout << "No marks found.\n";
    else cout << "Total: " << sum << "\n";
}

