void updateMarks(Student *stud, int studentCount,
                 Teacher *teach, int teacherCount)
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

    // Read all records into array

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

    // Update marks in array

    for(int i = 0; i < count; i++)
    {
        if(marksArray[i].studentId == id &&
           strcmp(marksArray[i].subject, subject) == 0 &&
           strcmp(marksArray[i].component, "Quiz1") == 0)
        {
            marksArray[i].marks = newMarks;
        }
    }

    // Rewrite original file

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
    char choice;

    cout << "\nAre you sure you want to delete all marks? (Y/N): ";
    cin >> choice;

    if(choice == 'Y' || choice == 'y')
    {
        ofstream output("marks.txt");

        if(!output)
        {
            cout << "\nMarks file opening failed!\n";
            return;
        }

        output << "StudentID,Subject,Component,Marks\n";

        output.close();

        cout << "\nAll marks deleted successfully!\n";
    }
    else
    {
        cout << "\nDelete operation cancelled!\n";
    }
}
