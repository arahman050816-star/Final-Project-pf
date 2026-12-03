void cleanStudents()
{
    ifstream input("students.txt");

    if (!input)
    {
        cout << "Student file opening failed\n";
        return;
    }

    Student *students = NULL;
    int count = 0;
    int valid = 0, invalid = 0;

    Student s;

    while (input >> s.studentId)
    {
        input.ignore();
        input.getline(s.name, 40, ',');
        input >> s.age;
        input.ignore();
        input.getline(s.gender, 8, ',');
        input.getline(s.contact, 12);

        if (input && s.studentId > 0 && strlen(s.name) > 0 &&
            s.age >= 16 && s.age <= 40 &&
            (strcmp(s.gender, "Male") == 0 || strcmp(s.gender, "Female") == 0) &&
            strlen(s.contact) == 11 && s.contact[0] == '0' && s.contact[1] == '3')
        {
            int correct = 1;

            for (int i = 0; i < 11; i++)
            {
                if (s.contact[i] < '0' || s.contact[i] > '9')
                    correct = 0;
            }

            if (correct == 1)
            {
                Student *newStudents = new Student[count + 1];

                for (int i = 0; i < count; i++)
                    newStudents[i] = students[i];

                newStudents[count] = s;

                delete[] students;
                students = newStudents;

                count++;
                valid++;
            }
            else
                invalid++;
        }
        else
            invalid++;
    }

    input.close();

    ofstream output("students.txt");

    if (!output)
    {
        cout << "Student file opening failed\n";
        delete[] students;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        output << students[i].studentId << ","
               << students[i].name << ","
               << students[i].age << ","
               << students[i].gender << ","
               << students[i].contact << "\n";
    }

    output.close();
    delete[] students;

    cout << "\nStudent File Cleaning Completed\n";
    cout << "Valid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << "\n";
}


void cleanTeachers()
{
    ifstream input("teachers.txt");

    if (!input)
    {
        cout << "Teacher file opening failed.\n";
        return;
    }

    Teacher *teachers = NULL;
    int count = 0;
    int valid = 0, invalid = 0;

    Teacher t;

    while (input >> t.teacherId)
    {
        input.ignore();
        input.getline(t.name, 40, ',');
        input.getline(t.department, 30, ',');
        input >> t.experience;
        input.ignore();
        input.getline(t.course, 30);

        if (input && t.teacherId > 0 && strlen(t.name) > 0 &&
            strlen(t.department) > 0 &&
            t.experience >= 0 && t.experience <= 45 &&
            strlen(t.course) > 0)
        {
            Teacher *newTeachers = new Teacher[count + 1];

            for (int i = 0; i < count; i++)
                newTeachers[i] = teachers[i];

            newTeachers[count] = t;

            delete[] teachers;
            teachers = newTeachers;

            count++;
            valid++;
        }
        else
            invalid++;
    }

    input.close();

    ofstream output("teachers.txt");

    if (!output)
    {
        cout << "Teacher file opening failed.\n";
        delete[] teachers;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        output << teachers[i].teacherId << ","
               << teachers[i].name << ","
               << teachers[i].department << ","
               << teachers[i].experience << ","
               << teachers[i].course << "\n";
    }

    output.close();
    delete[] teachers;

    cout << "\nTeacher File Cleaning Completed\n";
    cout << "Valid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << "\n";
}

void cleanAttendance()
{
    ifstream input("attendance.txt");

    if (!input)
    {
        cout << "Attendance file opening failed.\n";
        return;
    }

    input.ignore(1000, '\n');

    Attendance *records = NULL;
    int count = 0;
    int valid = 0, invalid = 0;

    Attendance a;

    while (input >> a.studentId)
    {
        input.ignore();
        input >> a.teacherId;
        input.ignore();
        input.getline(a.date, 12, ',');
        input.getline(a.status, 8);

        if (input && a.studentId > 0 && a.teacherId > 0 &&
            strlen(a.date) == 10 &&
            (strcmp(a.status, "Present") == 0 ||
             strcmp(a.status, "Absent") == 0))
        {
            Attendance *newRecords = new Attendance[count + 1];

            for (int i = 0; i < count; i++)
                newRecords[i] = records[i];

            newRecords[count] = a;

            delete[] records;
            records = newRecords;

            count++;
            valid++;
        }
        else
            invalid++;
    }

    input.close();

    ofstream output("attendance.txt");

    if (!output)
    {
        cout << "Attendance file opening failed.\n";
        delete[] records;
        return;
    }

    output << "StudentID,TeacherID,Date,Status\n";

    for (int i = 0; i < count; i++)
    {
        output << records[i].studentId << ","
               << records[i].teacherId << ","
               << records[i].date << ","
               << records[i].status << "\n";
    }

    output.close();
    delete[] records;

    cout << "\nAttendance File Cleaning Completed\n";
    cout << "Valid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << "\n";
}



void cleanMarks()
{
    ifstream input("marks.txt");

    if (!input)
    {
        cout << "Marks file opening failed.\n";
        return;
    }

    input.ignore(1000, '\n');

    MarkRecord *records = NULL;
    int count = 0;
    int valid = 0, invalid = 0;

    MarkRecord m;

    while (input >> m.studentId)
    {
        input.ignore();
        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');
        input >> m.marks;

        if (input && m.studentId > 0 &&
            strlen(m.subject) > 0 &&
            strlen(m.component) > 0 &&
            m.marks >= 0 && m.marks <= 100)
        {
            MarkRecord *newRecords = new MarkRecord[count + 1];

            for (int i = 0; i < count; i++)
                newRecords[i] = records[i];

            newRecords[count] = m;

            delete[] records;
            records = newRecords;

            count++;
            valid++;
        }
        else
            invalid++;
    }

    input.close();

    ofstream output("marks.txt");

    if (!output)
    {
        cout << "Marks file opening failed.\n";
        delete[] records;
        return;
    }

    output << "StudentID,Subject,Component,Marks\n";

    for (int i = 0; i < count; i++)
    {
        output << records[i].studentId << ","
               << records[i].subject << ","
               << records[i].component << ","
               << records[i].marks << "\n";
    }

    output.close();
    delete[] records;

    cout << "\nMarks File Cleaning Completed\n";
    cout << "Valid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << "\n";
}


