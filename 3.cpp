void addStudent(Student *&stud, int &count)
{
    Student s;

    while (true)
    {
        cout << "\nEnter Student ID: ";
        cin >> s.studentId;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number.\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            if (s.studentId <= 0)
                cout << "ID must be positive.\n";
            else if (findStudentById(stud, count, s.studentId) != NULL)
                cout << "ID already exists. Enter a unique ID.\n";
            else
                break;
        }
    }

    while (true)
    {
        cout << "Enter Student Name: ";
        cin.getline(s.name, 40);
        if (isValidName(s.name))
            break;
        cout << "Invalid name! Use letters and spaces only.\n";
    }

    while (true)
    {
        cout << "Enter Age (16 - 40): ";
        cin >> s.age;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number.\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            if (s.age < 16 || s.age > 40)
                cout << "Age must be between 16 and 40.\n";
            else
                break;
        }
    }

    while (true)
    {
        cout << "Enter Gender (Male / Female): ";
        cin.getline(s.gender, 8);
        if (strcmp(s.gender, "Male") == 0 || strcmp(s.gender, "Female") == 0)
            break;
        cout << "Invalid gender! Enter Male or Female.\n";
    }

    while (true)
    {
        cout << "Enter Contact (11 digits starting with 03): ";
        cin.getline(s.contact, 12);
        if (isValidContact(s.contact))
            break;
        cout << "Invalid contact! Must be 11 digits starting with 03.\n";
    }
    Student *temp = new Student[count + 1];
    for (int i = 0; i < count; i++) temp[i] = stud[i];
    temp[count] = s;
    delete[] stud;
    stud = temp;
    count++;
    saveStudents(stud, count);
    cout << "\nStudent added.\n";
}
void addTeacher(Teacher *&teach, int &count)
{
    Teacher t;

    while (true)
    {
        cout << "\nEnter Teacher ID: ";
        cin >> t.teacherId;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number.\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            if (t.teacherId <= 0)
                cout << "ID must be positive.\n";
            else if (findTeacherById(teach, count, t.teacherId) != NULL)
                cout << "ID already exists. Enter a unique ID.\n";
            else
                break;
        }
    }

    while (true)
    {
        cout << "Enter Teacher Name: ";
        cin.getline(t.name, 40);
        if (isValidName(t.name))
            break;
        cout << "Invalid name! Use letters and spaces only.\n";
    }

    while (true)
    {
        cout << "Enter Department: ";
        cin.getline(t.department, 30);
        if (isValidName(t.department))
            break;
        cout << "Invalid department! Use letters and spaces only.\n";
    }

    while (true)
    {
        cout << "Enter Experience in years (0 - 45): ";
        cin >> t.experience;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number.\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            if (t.experience < 0 || t.experience > 45)
                cout << "Experience must be between 0 and 45.\n";
            else
                break;
        }
    }

    while (true)
    {
        cout << "Enter Course Code (e.g., CS1002): ";
        cin.getline(t.course, 10);
        if (isValidCourse(t.course))
            break;
        cout << "Invalid course code! Use letters, digits, spaces, or hyphens.\n";
    }

    Teacher *temp = new Teacher[count + 1];
    for (int i = 0; i < count; i++) temp[i] = teach[i];
    temp[count] = t;
    delete[] teach;
    teach = temp;
    count++;
    saveTeachers(teach, count);
    cout << "\nTeacher added.\n";
