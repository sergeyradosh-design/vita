// vita.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>

using namespace std;
class Directory {
private:
    string companyName;
    string owner;
    string phone;
    string address;
    string activity;
public:
    Directory() {}
    Directory(string c, string o, string p, string a, string act)
        : companyName(c), owner(o), phone(p), address(a), activity(act) {
    }
    void saveToFile(ofstream& out) const {
        out << companyName << endl;
        out << owner << endl;
        out << phone << endl;
        out << address << endl;
        out << activity << endl;
        out << "-----" << endl;
    }
    bool loadFromFile(ifstream& in) {
        if (!getline(in, companyName)) return false;
        getline(in, owner);
        getline(in, phone);
        getline(in, address);
        getline(in, activity);
        string line;
        getline(in, line); 
        return true;
    }
    void show() const {
        cout << "Фірма: " << companyName << endl;
        cout << "Власник: " << owner << endl;
        cout << "Телефон: " << phone << endl;
        cout << "Адреса: " << address << endl;
        cout << "Рід діяльності: " << activity << endl;
        cout << "--------------------------" << endl;
    }
    bool contains(const string& key, int mode) const {
        switch (mode) {
        case 1: return companyName == key;
        case 2: return owner == key;
        case 3: return phone == key;
        case 4: return activity == key;
        default: return false;
        }
    }
};
void addRecord() {
    ofstream out("directory.txt", ios::app);
    string c, o, p, a, act;
    cout << "Назва фірми: ";
    getline(cin, c);
    cout << "Власник: ";
    getline(cin, o);
    cout << "Телефон: ";
    getline(cin, p);
    cout << "Адреса: ";
    getline(cin, a);
    cout << "Рід діяльності: ";
    getline(cin, act);
    Directory d(c, o, p, a, act);
    d.saveToFile(out);
    out.close();
}
void search(int mode) {
    ifstream in("directory.txt");
    Directory d;
    string key;
    bool found = false;
    cout << "Введіть значення для пошуку: ";
    getline(cin, key);
    while (d.loadFromFile(in)) {
        if (d.contains(key, mode)) {
            d.show();
            found = true;
        }
    }
    if (!found)
        cout << "Запис не знайдено.\n";
    in.close();
}
void showAll() {
    ifstream in("directory.txt");
    Directory d;
    while (d.loadFromFile(in)) {
        d.show();
    }
    in.close();
}

int main() {
    int choice;
    do {
        cout << "\n--- ДОВІДНИК ---\n";
        cout << "1. Додати запис\n";
        cout << "2. Пошук за назвою фірми\n";
        cout << "3. Пошук за власником\n";
        cout << "4. Пошук за телефоном\n";
        cout << "5. Пошук за родом діяльності\n";
        cout << "6. Показати всі записи\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
        case 1: addRecord(); break;
        case 2: search(1); break;
        case 3: search(2); break;
        case 4: search(3); break;
        case 5: search(4); break;
        case 6: showAll(); break;
        }
    } while (choice != 0);
    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
