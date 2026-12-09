#include <iostream>
#include <fstream>
#include <vector>
#include <format>
#include <string>

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

void stars();
void main_menu();
bool getData (vector<menuItemType>& menu, string& food_column_name, string& price_column_name);
void showMenu (vector<menuItemType> menuList, string food_column_name, string price_column_name);


int main() {
    vector<menuItemType> menuList;
    string food_column_name, price_column_name;
    int ivestis;

    if (getData (menuList, food_column_name, price_column_name) == false) {
        cout << "Programa išjungiama, patikrinkite menių failą" << endl;
        return 0;
    }

    do {
        main_menu();
        cin >> ivestis;

        if (ivestis < 1 || ivestis > 3) {
            cout << "Įveskite pasirinkimą nuo 1 iki 3. Arba įveskite 4, jeigu norite išjungti programą" << endl;
        }

        switch (ivestis) {
            case 1:
                showMenu(menuList, food_column_name, price_column_name);
            break;
        }
    } while (ivestis != 4);

    return 0;
}

void stars() {
    for (int i = 1; i < 50; i++) {
        cout << "*";
    }
    cout << endl;
}

void main_menu() {
    cout << endl;
    stars();
    cout << setw(25) << "MENIU" << endl;
    stars();
    cout << "1. Perziureti pusryčių meniu." << endl;
    cout << "2. Užsakyti pusryčius." << endl;
    cout << "3. Parodyti ir įrašyti sąskaitą." << endl;
    cout << "4. Išjungti programą." << endl;
    stars();
    cout << "Pasirinkimą įveskite čia:" << endl;
}

bool getData (vector<menuItemType>& menu, string& food_column_name, string& price_column_name) {
    ifstream Meniu("../meniu.txt");

    if (!Meniu.is_open()) {
        cout << "Nepavyko atsidaryti failo" << endl;
        return false;
    }

    getline (Meniu, food_column_name, ',');
    getline (Meniu, price_column_name);

    menuItemType item;

    while (getline(Meniu, item.menuItem, ',')) {
        Meniu >> item.menuPrice;
        Meniu.ignore();

        menu.push_back(item);
    }

    Meniu.close();
    return true;
}

void showMenu (vector<menuItemType> menuList, string food_column_name, string price_column_name) {
    cout << format("{:<45} | {:>10}", food_column_name, price_column_name) << endl;
    cout << string(60, '-') << endl;

    for (int i = 0; i < menuList.size(); i++) {
        cout << format("{0:<4} {1:<45}{2:>9.2f}", to_string(i+1) + ".", menuList[i].menuItem, menuList[i].menuPrice) << endl;
    }
}
