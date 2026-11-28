void cleanStudents()
{
    ifstream input("students.txt");

    if(!input)
    {
        cout << "Student file opening failed!" << endl;
        return;
    }

    Student validStudents[100];
    Student s;

    int valid = 0, invalid = 0;

    while(input >> s.studentId)
    {
        input.ignore();

        input.getline(s.name, 40, ',');

        input >> s.age;
        input.ignore();

        input.getline(s.gender, 8, ',');

        input.getline(s.contact, 12);

        if(input &&
           s.studentId > 0 &&
           strlen(s.name) > 0 &&
           s.age >= 16 && s.age <= 40 &&
           (strcmp(s.gender, "Male") == 0 ||
            strcmp(s.gender, "Female") == 0) &&
           strlen(s.contact) == 11 &&
           s.contact[0] == '0' &&
           s.contact[1] == '3')
        {
            int correct = 1;

            for(int i = 0; i < 11; i++)
            {
                if(s.contact[i] < '0' || s.contact[i] > '9')
                    correct = 0;
            }

            for(int i = 0; i < valid; i++)
            {
                if(validStudents[i].studentId == s.studentId)
                    correct = 0;
            }

            if(correct == 1 && valid < 100)
            {
                validStudents[valid] = s;
                valid++;
            }
            else
            {
                invalid++;
            }
        }
        else
        {
            invalid++;
        }
    }

    input.close();

    ofstream output("students.txt");

    if(!output)
    {
        cout << "Student file opening failed!" << endl;
        return;
    }

    for(int i = 0; i < valid; i++)
    {
        output << validStudents[i].studentId << ","
               << validStudents[i].name << ","
               << validStudents[i].age << ","
               << validStudents[i].gender << ","
               << validStudents[i].contact << endl;
    }

    output.close();

    cout << "\nStudent Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}






void cleanTeachers()
{
    ifstream input("teachers.txt");

    if(!input)
    {
        cout << "Teacher file opening failed!" << endl;
        return;
    }

    Teacher validTeachers[100];
    Teacher t;

    int valid = 0, invalid = 0;

    while(input >> t.teacherId)
    {
        input.ignore();

        input.getline(t.name, 40, ',');
        input.getline(t.department, 30, ',');

        input >> t.experience;
        input.ignore();

        input.getline(t.course, 30);

        int correct = 1;

        if(!input ||
           t.teacherId <= 0 ||
           strlen(t.name) == 0 ||
           strlen(t.department) == 0 ||
           t.experience < 0 ||
           t.experience > 45 ||
           strlen(t.course) == 0 ||
           strlen(t.course) > 9)
        {
            correct = 0;
        }

        for(int i = 0; i < strlen(t.course); i++)
        {
            if(!((t.course[i] >= 'A' && t.course[i] <= 'Z') ||
                 (t.course[i] >= 'a' && t.course[i] <= 'z') ||
                 (t.course[i] >= '0' && t.course[i] <= '9')))
            {
                correct = 0;
            }
        }

        for(int i = 0; i < valid; i++)
        {
            if(validTeachers[i].teacherId == t.teacherId)
                correct = 0;
        }

        if(correct == 1 && valid < 100)
        {
            validTeachers[valid] = t;
            valid++;
        }
        else
        {
            invalid++;
        }
    }

    input.close();

    ofstream output("teachers.txt");

    if(!output)
    {
        cout << "Teacher file opening failed!" << endl;
        return;
    }

    for(int i = 0; i < valid; i++)
    {
        output << validTeachers[i].teacherId << ","
               << validTeachers[i].name << ","
               << validTeachers[i].department << ","
               << validTeachers[i].experience << ","
               << validTeachers[i].course << endl;
    }

    output.close();

    cout << "\nTeacher Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}


void cleanAttendance()
{
    ifstream input("attendance.txt");

    if(!input)
    {
        cout << "Attendance file opening failed!" << endl;
        return;
    }

    Attendance validAttendance[500];
    Attendance a;

    char header[100];

    if(input.peek() == 'S')
        input.getline(header, 100);

    int valid = 0, invalid = 0;

    while(input >> a.studentId)
    {
        input.ignore();

        input >> a.teacherId;
        input.ignore();

        input.getline(a.date, 12, ',');
        input.getline(a.status, 8);

        int correct = 1;

        if(!input ||
           a.studentId <= 0 ||
           a.teacherId <= 0 ||
           strlen(a.date) != 10 ||
           (strcmp(a.status, "Present") != 0 &&
            strcmp(a.status, "Absent") != 0))
        {
            correct = 0;
        }

        for(int i = 0; i < valid; i++)
        {
            if(validAttendance[i].studentId == a.studentId &&
               validAttendance[i].teacherId == a.teacherId &&
               strcmp(validAttendance[i].date, a.date) == 0)
            {
                correct = 0;
            }
        }

        if(correct == 1 && valid < 500)
        {
            validAttendance[valid] = a;
            valid++;
        }
        else
        {
            invalid++;
        }
    }

    input.close();

    ofstream output("attendance.txt");

    if(!output)
    {
        cout << "Attendance file opening failed!" << endl;
        return;
    }

    output << "StudentID,TeacherID,Date,Status\n";

    for(int i = 0; i < valid; i++)
    {
        output << validAttendance[i].studentId << ","
               << validAttendance[i].teacherId << ","
               << validAttendance[i].date << ","
               << validAttendance[i].status << endl;
    }

    output.close();

    cout << "\nAttendance Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}



void cleanMarks()
{
    ifstream input("marks.txt");

    if(!input)
    {
        cout << "Marks file opening failed!" << endl;
        return;
    }

    MarkRecord validMarks[500];
    MarkRecord m;

    char header[100];

    if(input.peek() == 'S')
        input.getline(header, 100);

    int valid = 0, invalid = 0;

    while(input >> m.studentId)
    {
        input.ignore();

        input.getline(m.subject, 10, ',');
        input.getline(m.component, 12, ',');

        input >> m.marks;
        input.ignore();

        int correct = 1;

        if(!input ||
           m.studentId <= 0 ||
           strlen(m.subject) == 0 ||
           strlen(m.component) == 0 ||
           m.marks < 0 ||
           m.marks > 100)
        {
            correct = 0;
        }

        for(int i = 0; i < valid; i++)
        {
            if(validMarks[i].studentId == m.studentId &&
               strcmp(validMarks[i].subject, m.subject) == 0 &&
               strcmp(validMarks[i].component, m.component) == 0)
            {
                correct = 0;
            }
        }

        if(correct == 1 && valid < 500)
        {
            validMarks[valid] = m;
            valid++;
        }
        else
        {
            invalid++;
        }
    }

    input.close();

    ofstream output("marks.txt");

    if(!output)
    {
        cout << "Marks file opening failed!" << endl;
        return;
    }

    output << "StudentID,Subject,Component,Marks\n";

    for(int i = 0; i < valid; i++)
    {
        output << validMarks[i].studentId << ","
               << validMarks[i].subject << ","
               << validMarks[i].component << ","
               << validMarks[i].marks << endl;
    }

    output.close();

    cout << "\nMarks Cleaning Completed!";
    cout << "\nValid Records: " << valid;
    cout << "\nInvalid Records: " << invalid << endl;
}
