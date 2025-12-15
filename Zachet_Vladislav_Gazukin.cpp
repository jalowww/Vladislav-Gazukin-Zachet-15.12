#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

class Employee {
private:
    string name1;
    int id1;
    double salary1;
public:
    Employee(const string& name, int id, double salary) {
        name1 = name;
        id1 = id;
        salary1 = salary;
    }
    string getName(){
        return name1;
    }
    int getId(){
        return id1;
    }
    double getSalary(){
        return salary1;
    }
    void setSalary(double newSalary){
        salary1 = newSalary;
    }
};

bool isValidEmployeeData(const string& name, int id, double salary){
    if (name.empty()) return false;
    if (id <= 0) return false;
    if (salary < 0) return false;
    return true;
}

void saveToFile(Employee rabotniki[], int size, const string& filename){
    ofstream out(filename);
    if (!out) {
        cout << "Ошибка открытия\n";
        return;
    }
    for (int i=0; i<size; ++i){
        out << rabotniki[i].getId() << " "
            << rabotniki[i].getName() << " "
            << rabotniki[i].getSalary() << "\n";
    }
}

int main() {
    vector<Employee> rabotniki;
    rabotniki.reserve(5);
    while (rabotniki.size() <3){
        string name;
        int id;
        double salary;
        cout << "Имя: ";
        cin >> name;              // В задании сказано "имя", про фамилию ничего, так что для простоты оставил cin
        cout << "ID: ";
        cin >> id;
        cout << "Зарплата: ";
        cin >> salary;

        if (!isValidEmployeeData(name, id, salary)){
            cout << "Данные неверны\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        rabotniki.emplace_back(name,id,salary);
    }

    cout << "Список сотрудников: \n";
    for (int i = 0; i<(int)rabotniki.size(); ++i){
        cout << "ID: " << rabotniki[i].getId()
             <<", Name: " << rabotniki[i].getName()
             << ", Salary: " << rabotniki[i].getSalary() << "\n";
    }

    saveToFile(rabotniki.data(), (int)rabotniki.size(), "employees.txt");
    return 0;

}
