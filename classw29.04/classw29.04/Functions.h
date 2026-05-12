#pragma once
enum Menu {
    EXIT = 0,
    ADD_STUDENT,
    DELETE_STUDENT,
    SHOW_ALL,
    SEARCH_BY_ID,
    SORT_BY_NAME,
    SORT_BY_AVG,
    CLEAR_ALL
};
Student createStudent()
{
    cin.ignore();
    Student std{};
    static uint id=1;
    std.id=id++;
    const int N=20;
    char n[N];
    cout<<"Enter name: ";
    cin.getline(n,N);
    std.name=new char[strlen(n)+1];
    strcpy(std.name,n);
    cout<<"Enter average: ";
    cin>>std.average;
    cout<<"BithdayDate (year,month,day): ";
    cin>>std.birthdayDate.year;
    cin>>std.birthdayDate.month;
    cin>>std.birthdayDate.day;
    
    return std;
}
void showStudent(const Student& std)
{
    cout<<std.id<<'\t'<<std.name<<'\t'<<std.average<<'\t'<<std.birthdayDate.day<<'.'<<std.birthdayDate.month<<'.'<<std.birthdayDate.year<<endl;
}
void showAll(const Student* students,uint size)
{
    for(uint i=0;i<size;i++)
    {
        showStudent(students[i]);
    }
}
void clearNames(Student* students,uint size)
{
    for(int i=0;i<size;i++)
    {
        delete[] students[i].name;
    }
}
void clear(Student* students,uint size)
{
    clearNames(students,size);
    delete[] students;
    
}
void searchStudentId(Student* students, uint size, uint searchId)
{
    bool isFound=false;
    for(uint i=0;i<size;i++)
    {
        if(students[i].id==searchId)
        {
            showStudent(students[i]);
            isFound = true;
            break;
        }
    }
    if (!isFound)
    {
        cout<<"Student with ID: " <<searchId<< " not found!"<<endl;
    }
}
void addStudent(Student*& students, uint& size, const Student& newStudent)
{
    Student* temp = new Student[size + 1];
    for (uint i = 0; i < size; i++)
    {
        temp[i] = students[i];
    }
    temp[size] = newStudent;
    delete[] students;
    students = temp;
    size++;
}
void deleteStudent(Student*& students, uint& size, uint searchId)
{
    bool isFound=false;
    uint indexDelete=-1;
    for(uint i=0;i<size;i++)
    {
        if(students[i].id==searchId)
        {
            indexDelete = i;
            isFound = true;
            break;
        }
    }
    if(!isFound)
    {
        cout<<"Student with ID: "<<searchId<<" not found!"<<endl;
    }
    if(size==1)
    {
        delete[] students[0].name;
        delete[] students;
        students=nullptr;
        size=0;
        return;
        }
        Student* temp=new Student[size - 1];
    for(uint i=0, j = 0;i<size;i++)
    {
        if (i != indexDelete)
        {
            temp[j++] = students[i];
        }
        else
        {
            delete[] students[i].name;
        }
        }
    delete[] students;
    students=temp;
    size--;
}
void sortByName(Student* students,uint size)
{
    for(uint i=0;i<size-1;i++)
    {
        for(uint j=0;j<size-1-i;j++)
        {
            if(strcmp(students[j].name,students[j+1].name)>0)
            {
                Student temp=students[j];
                students[j]=students[j+1];
                students[j+1]=temp;
            }
        }
    }
}
void sortByAverage(Student* students,uint size)
{
    for(uint i=0;i<size-1;i++)
    {
        for(uint j=0;j<size-1-i;j++)
        {
            if(students[j].average>students[j+1].average)
            {
                Student temp=students[j];
                students[j]=students[j+1];
                students[j+1]=temp;
            }
        }
    }
}
void printMenu() {
    cout << "\n ACADEMY MENU \n";
    cout << ADD_STUDENT << " Add new student"<<endl;
    cout << DELETE_STUDENT << " Delete student by ID"<<endl;
    cout << SHOW_ALL << " Show all students"<<endl;
    cout << SEARCH_BY_ID << " Search student by ID"<<endl;
    cout << SORT_BY_NAME << " Sort by name"<<endl;
    cout << SORT_BY_AVG << " Sort by average score"<<endl;
    cout << CLEAR_ALL << " Clear all records"<<endl;
    cout << EXIT << " Exit"<<endl;
    cout << endl;
    cout << " Enter your choice: ";
}
void runAcademy() {
    uint size = 0;
    Student* students = nullptr;
    int choice;
    do {
        printMenu();
        cin >> choice;
        switch(choice){
        case ADD_STUDENT: {
        Student newStudent = createStudent();
        addStudent(students, size, newStudent);
        break;
        }
        case DELETE_STUDENT: {
            uint id;
            cout << "Enter ID to delete: ";
            cin >> id;
            deleteStudent(students, size, id);
            break;
        }
            case SHOW_ALL:
            showAll(students, size);
            break;
            case SEARCH_BY_ID: {
            uint id;
            cout << "Enter ID to search: ";
            cin >> id;
            searchStudentId(students, size, id);
            break;
            }
            case SORT_BY_NAME:
            sortByName(students, size);
            break;
            case SORT_BY_AVG:
            sortByAverage(students, size);
            break;
            case CLEAR_ALL:
            clear(students, size);
            students = nullptr;
            size = 0;
            break;
            case EXIT:
            cout << "!EXIT!"<<endl;
            clear(students, size);
            students = nullptr;
            size = 0;
            break;
        }
    } while(choice != EXIT);
}
