#include <iostream>
using namespace std;
#include "Header.h"
#include "Functions.h"
//1) Створіть функцію, яка дозволяє додати студента у динамічний масив студентів
//2) Створіть функцію, яка за ID студента видаляє студента з динамічного масива студентів
int main()
{
    uint size;
    uint stId = 0;
    uint dId = 0;
    cout<<"Enter size of students: ";
    cin>>size;
    Student* students=new Student[size];
    for(uint i=0;i<size;i++)
    {
        students[i]=createStudent();
    }
    for(uint i=0;i<size;i++)
    {
        showStudent(students[i]);
    }
    cout<<"Search Id: ";
    cin>>stId;
    searchStudentId(students,size,stId);
    cout << "Add new Student" << endl;
    Student newStudent = createStudent();
    addStudent(students, size, newStudent);
    cout << "Added Student!" << endl;
    for (uint i = 0; i < size; i++) showStudent(students[i]);
    cout<<"Delete Student with Id: ";
    cin>>dId;
    deleteStudent(students, size, dId);
    cout << "New Class" << endl;
    for (uint i = 0; i < size; i++) showStudent(students[i]);
    delete[] students;
    return 0;
}
