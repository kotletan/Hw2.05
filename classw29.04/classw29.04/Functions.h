#pragma once
//1) Створіть функцію, яка дозволяє додати студента у динамічний масив студентів
//2) Створіть функцію, яка за ID студента видаляє студента з динамічного масива студентів
//створення студента
Student createStudent()
{
    cin.ignore();
    Student std{};
    static uint id=1;
    std.id=id++;
    const int N=20;
//    char n[N];
//    cout<<"Enter name: ";
//    cin.getline(n,N);
//    std.name = n;//-wrong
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

//відображення студента
void showStudent(const Student& std)
{
    cout<<std.id<<'\t'<<std.name<<'\t'<<std.average<<'\t'<<std.birthdayDate.day<<'.'<<std.birthdayDate.month<<'.'<<std.birthdayDate.year<<endl;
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
