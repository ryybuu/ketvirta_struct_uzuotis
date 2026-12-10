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

struct orderCart {
    string itemName;
    int itemQuantity;
    double itemPrice;
};

void stars();

void main_menu();

bool getData(vector<menuItemType> &menu, string &food_column_name, string &price_column_name);

void showMenu(vector<menuItemType> menuList, string food_column_name, string price_column_name);

void orderCartCalculation(vector<menuItemType> menuList, vector<orderCart> &orderCartList);

void printCheck(ostream &output, const vector<orderCart> &orderCartList);


int main() {
    vector<menuItemType> menuList;
    vector<orderCart> orderCartList;
    string food_column_name, price_column_name;
    int ivestis;

    if (getData(menuList, food_column_name, price_column_name) == false) {
        cout << "Programa išjungiama, patikrinkite menių failą" << endl;
        return 0;
    }

    do {
        main_menu();
        cin >> ivestis;

        if (ivestis < 1 || ivestis > 4) {
            cout << "Įveskite pasirinkimą nuo 1 iki 3. Arba įveskite 4, jeigu norite išjungti programą" << endl;
        }

        switch (ivestis) {
            case 1:
                showMenu(menuList, food_column_name, price_column_name);
                break;
            case 2:
                if (!orderCartList.empty()) {
                    int pasirinkimas;

                    cout << "Užsakymas jau egzistuoja. Ką norėtumėte daryti?:" << endl;
                    do {
                        cout << "1. Sukurti naują uzsakymą" << endl;
                        cout << "2. Grizti į pagrindinį menių" << endl;
                        cin >> pasirinkimas;
                    } while (pasirinkimas < 1 || pasirinkimas > 2);

                    if (pasirinkimas == 1) {
                        orderCartList.clear();
                    } else {
                        break;
                    }
                }
                orderCartCalculation(menuList, orderCartList);
                break;
            case 3: {
                if (orderCartList.empty()) {
                    cout << "Užsakymas dar neįvestas, pirmiausiai pasirinkite patiekalus" << endl;
                    break;
                }

                ofstream fileOutput("../receipt.txt");

                if (!fileOutput.is_open()) {
                    cout << "Nepavyko sukurti receipt.txt" << endl;
                    break;
                }

                printCheck(cout, orderCartList);
                printCheck(fileOutput, orderCartList);

                fileOutput.close();
                break;
            }
            case 4:
                cout << "Programa išjungiama.." << endl;
                break;
            default:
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

bool getData(vector<menuItemType> &menu, string &food_column_name, string &price_column_name) {
    ifstream Meniu("../meniu.txt");

    if (!Meniu.is_open()) {
        cout << "Nepavyko atsidaryti failo" << endl;
        return false;
    }

    getline(Meniu, food_column_name, ',');
    getline(Meniu, price_column_name);

    menuItemType item;

    while (getline(Meniu, item.menuItem, ',')) {
        Meniu >> item.menuPrice;
        Meniu.ignore();

        menu.push_back(item);
    }

    Meniu.close();
    return true;
}

void showMenu(vector<menuItemType> menuList, string food_column_name, string price_column_name) {
    cout << format("{:<45} | {:>10}", food_column_name, price_column_name) << endl;
    cout << string(60, '-') << endl;

    for (int i = 0; i < menuList.size(); i++) {
        cout << format("{0:<4} {1:<45}{2:>9.2f}", to_string(i + 1) + ".", menuList[i].menuItem,
                       menuList[i].menuPrice) << endl;
    }
}

void orderCartCalculation(vector<menuItemType> menuList, vector<orderCart> &orderCartList) {
    int prekes_pasirinkimas;
    int porciju_kiekis;
    orderCart item;

    cout << "Įveskite pasirinktos prekės eilės numerį ir kiekį. Norėdami pabaigti įvedimą įrašykite 0:" << endl;

    while (true) {
        cin >> prekes_pasirinkimas;
        if (prekes_pasirinkimas == 0) {
            break;
        }

        if (prekes_pasirinkimas < 1 || prekes_pasirinkimas > menuList.size()) {
            cout << format("Iveskite skaičių nuo 1 iki {0}:", menuList.size()) << endl;
            continue;
        }

        do {
            cout << "Įveskite porcijų kiekį:" << endl;
            cin >> porciju_kiekis;

            if (porciju_kiekis < 1) {
                cout << "Kiekis turi būti daugiau už 0" << endl;
            }
        } while (porciju_kiekis < 1);

        item.itemName = menuList[prekes_pasirinkimas - 1].menuItem;
        item.itemPrice = menuList[prekes_pasirinkimas - 1].menuPrice;
        item.itemQuantity = porciju_kiekis;

        orderCartList.push_back(item);

        cout << "Patiekalas pridėtas į užsakymą!" << endl;
        cout << "Įveskite kito patiekalo numerį arba 0, jeigu norite išeiti:" << endl;
    }
}

void printCheck(ostream &output, const vector<orderCart> &orderCartList) {
    double tarpineSuma = 0;

    output << string(60, '-') << endl;
    output << "Sveiki atvykę į restoraną Waffle house" << endl;
    output << string(60, '-') << endl;
    for (int i = 0; i < orderCartList.size(); i++) {
        double eilutesSuma = orderCartList[i].itemPrice * (orderCartList[i].itemQuantity);

        tarpineSuma += eilutesSuma;

        output << format("{0:<4} {1:<40} {2:>10.2f} EUR",
                       orderCartList[i].itemQuantity,
                       orderCartList[i].itemName,
                       eilutesSuma) << endl;
    }

    double pvmSuma = tarpineSuma * 0.21;
    double moketinaSuma = tarpineSuma + pvmSuma;

    output << string(60, '-') << endl;
    output << format("{:<45} {:>10.2f} EUR", "Tarpinė suma:", tarpineSuma) << endl;
    output << format("{:<45} {:>10.2f} EUR", "Mokesčiai (21%):", pvmSuma) << endl;
    output << format("{:<45} {:>10.2f} EUR", "Galutinė suma:", moketinaSuma) << endl;
}
