#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include "Studenti.h"

using namespace std;

const string FAJLLI = "data/studentet.txt";

void ruajStudentet(const vector<Studenti>& studentet) {
    ofstream dalje(FAJLLI.c_str());

    if (!dalje) {
        cout << "Gabim gjate ruajtjes se te dhenave.\n";
        return;
    }

    for (size_t i = 0; i < studentet.size(); i++) {
        dalje << studentet[i].id << "|"
              << studentet[i].emri << "|"
              << studentet[i].mbiemri << "|"
              << studentet[i].nota << "\n";
    }
}

void lexoStudentet(vector<Studenti>& studentet) {
    ifstream hyrje(FAJLLI.c_str());
    if (!hyrje) {
        return;
    }

    Studenti s;
    char ndar = '|';

    while (hyrje >> s.id >> ndar) {
        getline(hyrje, s.emri, '|');
        getline(hyrje, s.mbiemri, '|');
        hyrje >> s.nota;
        hyrje.ignore(numeric_limits<streamsize>::max(), '\n');
        studentet.push_back(s);
    }
}

bool ekzistonID(const vector<Studenti>& studentet, int id) {
    for (size_t i = 0; i < studentet.size(); i++) {
        if (studentet[i].id == id) {
            return true;
        }
    }
    return false;
}

void shtoStudent(vector<Studenti>& studentet) {
    Studenti s;

    cout << "\nID e studentit: ";
    cin >> s.id;

    if (ekzistonID(studentet, s.id)) {
        cout << "Ky ID ekziston. Provo nje ID tjeter.\n";
        return;
    }

    cout << "Emri: ";
    cin >> s.emri;
    cout << "Mbiemri: ";
    cin >> s.mbiemri;
    cout << "Nota (5-10): ";
    cin >> s.nota;

    if (cin.fail() || s.nota < 5 || s.nota > 10) {
        cout << "Te dhenat nuk jane valide.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    studentet.push_back(s);
    ruajStudentet(studentet);
    cout << "Studenti u shtua me sukses.\n";
}

void shfaqStudentet(const vector<Studenti>& studentet) {
    if (studentet.empty()) {
        cout << "\nNuk ka ende studente te regjistruar.\n";
        return;
    }

    cout << "\n--- Lista e studenteve ---\n";
    cout << "ID\tEmri\tMbiemri\tNota\n";

    for (size_t i = 0; i < studentet.size(); i++) {
        cout << studentet[i].id << "\t"
             << studentet[i].emri << "\t"
             << studentet[i].mbiemri << "\t"
             << studentet[i].nota << "\n";
    }
}

void kerkoStudent(const vector<Studenti>& studentet) {
    int id;
    cout << "\nShkruaj ID e studentit: ";
    cin >> id;

    for (size_t i = 0; i < studentet.size(); i++) {
        if (studentet[i].id == id) {
            cout << "Studenti u gjet:\n";
            cout << "Emri: " << studentet[i].emri << "\n";
            cout << "Mbiemri: " << studentet[i].mbiemri << "\n";
            cout << "Nota: " << studentet[i].nota << "\n";
            return;
        }
    }

    cout << "Nuk u gjet student me kete ID.\n";
}

void llogaritMesataren(const vector<Studenti>& studentet) {
    if (studentet.empty()) {
        cout << "\nNuk ka nota per t'u llogaritur.\n";
        return;
    }

    double shuma = 0;
    for (size_t i = 0; i < studentet.size(); i++) {
        shuma += studentet[i].nota;
    }

    cout << "\nMesatarja e notave eshte: "
         << shuma / studentet.size() << "\n";
}

int main() {
    vector<Studenti> studentet;
    lexoStudentet(studentet);

    int zgjedhja;

    do {
        cout << "\n================================\n";
        cout << "   MENAXHIMI I STUDENTEVE\n";
        cout << "================================\n";
        cout << "1. Shto student\n";
        cout << "2. Shfaq te gjithe studentet\n";
        cout << "3. Kerko student sipas ID-se\n";
        cout << "4. Llogarit mesataren e notave\n";
        cout << "0. Dil nga programi\n";
        cout << "Zgjedhja: ";
        cin >> zgjedhja;

        if (cin.fail()) {
            cout << "Ju lutem shkruani nje numer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (zgjedhja) {
            case 1:
                shtoStudent(studentet);
                break;
            case 2:
                shfaqStudentet(studentet);
                break;
            case 3:
                kerkoStudent(studentet);
                break;
            case 4:
                llogaritMesataren(studentet);
                break;
            case 0:
                cout << "Programi u mbyll.\n";
                break;
            default:
                cout << "Zgjedhje e pavlefshme. Provo perseri.\n";
        }
    } while (zgjedhja != 0);

    return 0;
}
