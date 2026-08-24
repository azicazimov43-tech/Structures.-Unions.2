#include <iostream>
#include <cstring>
using namespace std;

struct Student
{
    char surname[50];
    char name[50];
    char patronymic[50];

    unsigned int grades : 10;
};

void inputStudent(Student& student)
{
    cout << "Прізвище: ";
    cin >> student.surname;

    cout << "Ім'я: ";
    cin >> student.name;

    cout << "По батькові: ";
    cin >> student.patronymic;

    student.grades = 0;
}

void setGrades(Student& student)
{
    student.grades = 0;

    for (int i = 0; i < 10; i++)
    {
        int grade;

        cout << "Предмет " << i + 1
            << " (1 - склав, 0 - не склав): ";

        cin >> grade;

        if (grade == 1)
            student.grades |= (1 << i);
    }
}

void printStudent(Student student)
{
    cout << student.surname << " "
        << student.name << " "
        << student.patronymic << endl;
}

void printGrades(Student student)
{
    for (int i = 0; i < 10; i++)
    {
        if (student.grades & (1 << i))
            cout << "Предмет " << i + 1 << ": склав" << endl;
        else
            cout << "Предмет " << i + 1 << ": не склав" << endl;
    }
}

double average(Student student)
{
    int passed = 0;

    for (int i = 0; i < 10; i++)
    {
        if (student.grades & (1 << i))
            passed++;
    }

    return passed;
}

int main()
{
    Student student;

    cout << "Введення даних студента" << endl;
    inputStudent(student);

    cout << "\nОцінки:" << endl;
    setGrades(student);

    cout << "\nІнформація:" << endl;
    printStudent(student);

    cout << "\nОцінки:" << endl;
    printGrades(student);

    cout << "Середній бал: "
        << average(student) << endl;

    Student students[100];
    int count = 0;

    int choice;

    do
    {
        cout << "\n1. Додати студента" << endl;
        cout << "2. Проставити оцінки" << endl;
        cout << "3. Список студентів" << endl;
        cout << "4. Оцінки студента" << endl;
        cout << "5. Боржники" << endl;
        cout << "0. Вихід" << endl;

        cin >> choice;

        if (choice == 1)
        {
            if (count < 100)
            {
                inputStudent(students[count]);
                count++;
            }
        }
        else if (choice == 2)
        {
            int index;

            cout << "Номер студента: ";
            cin >> index;

            if (index >= 1 && index <= count)
                setGrades(students[index - 1]);
        }
        else if (choice == 3)
        {
            for (int i = 0; i < count; i++)
            {
                cout << i + 1 << ". ";
                printStudent(students[i]);
            }
        }
        else if (choice == 4)
        {
            int index;

            cout << "Номер студента: ";
            cin >> index;

            if (index >= 1 && index <= count)
            {
                printStudent(students[index - 1]);
                printGrades(students[index - 1]);
            }
        }
        else if (choice == 5)
        {
            for (int i = 0; i < count; i++)
            {
                if (students[i].grades != 1023)
                {
                    cout << i + 1 << ". ";
                    printStudent(students[i]);
                }
            }
        }

    } while (choice != 0);

    return 0;
}