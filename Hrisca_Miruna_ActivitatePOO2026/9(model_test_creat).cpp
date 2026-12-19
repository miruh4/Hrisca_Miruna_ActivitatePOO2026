#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>
using namespace std;

class ContBancar {
private:
    static int numarConturi;
    const int idCont;
    char* titular;
    double sold;

public:
    ContBancar() : idCont(++numarConturi) {
        this->titular = new char[strlen("Anonim") + 1];
        strcpy(this->titular, "Anonim");
        this->sold = 0;
    }

    ContBancar(const char* nume, double suma) : idCont(++numarConturi) {
        if (nume == nullptr || strspn(nume, " \t\r\n") == strlen(nume)) {
            nume = "Anonim";
        }
        this->titular = new char[strlen(nume) + 1];
        strcpy(this->titular, nume);
        this->sold = (isfinite(suma) && suma >= 0) ? suma : 0;
    }

    ~ContBancar() {
        delete[] this->titular;
    }

    // Obiect nou: ID nou si memorie proprie pentru nume.
    ContBancar(const ContBancar& c) : idCont(++numarConturi) {
        this->titular = new char[strlen(c.titular) + 1];
        strcpy(this->titular, c.titular);
        this->sold = c.sold;
    }

    // Obiect deja existent: se pastreaza ID-ul din stanga.
    ContBancar& operator=(const ContBancar& c) {
        if (this != &c) {
            char* copie = new char[strlen(c.titular) + 1];
            strcpy(copie, c.titular);
            delete[] this->titular;
            this->titular = copie;
            this->sold = c.sold;
        }
        return *this;
    }

    friend ostream& operator<<(ostream& out, const ContBancar& c) {
        ios::fmtflags formatInitial = out.flags();
        streamsize precizieInitiala = out.precision();
        out << "ID " << c.idCont << " | " << c.titular << " | "
            << fixed << setprecision(2) << c.sold << " lei";
        out.flags(formatInitial);
        out.precision(precizieInitiala);
        return out;
    }

    friend istream& operator>>(istream& in, ContBancar& c);

    void operator+=(double suma) {
        if (suma > 0 && isfinite(suma) && isfinite(this->sold + suma)) {
            this->sold += suma;
        }
    }

    bool operator!() const {
        return this->sold == 0;
    }
};

int ContBancar::numarConturi = 0;

// Functie friend definita in afara clasei, ca la seminar.
istream& operator>>(istream& in, ContBancar& c) {
    string nume, linieSold;
    double suma;

    // Citim in variabile locale. O eroare nu trebuie sa schimbe contul.
    if (!getline(in, nume) || !getline(in, linieSold) ||
        nume.find_first_not_of(" \t\r") == string::npos) {
        in.setstate(ios::failbit);
        return in;
    }

    // Respingem si texte precum "300abc".
    istringstream citireSold(linieSold);
    char caracterInPlus;
    if (!(citireSold >> suma) || !isfinite(suma) || suma < 0 ||
        (citireSold >> caracterInPlus)) {
        in.setstate(ios::failbit);
        return in;
    }

    char* copie = new char[nume.length() + 1];
    strcpy(copie, nume.c_str());
    delete[] c.titular;
    c.titular = copie;
    c.sold = suma;
    return in;
}

int main() {
    // 1. Constructori, afisare si validari
    ContBancar c1;
    ContBancar c2("Ana Popescu", 1000);
    ContBancar c3(nullptr, 70);
    ContBancar c4("Maria Stan", -10);
    ContBancar c5("   ", 25);
    cout << c1 << endl << c2 << endl << c3 << endl << c4 << endl << c5 << endl;

    // 2. Operatorul ! in ambele situatii
    cout << "Sold zero la c1? " << (!c1 ? "DA" : "NU") << endl;
    cout << "Sold zero la c2? " << (!c2 ? "DA" : "NU") << endl;

    // 3. Depunere valida, suma negativa si zero
    c2 += 250.50;
    c2 += -100;
    c2 += 0;
    cout << "Dupa depuneri: " << c2 << endl;

    // 4. Constructor de copiere, atribuire si autoatribuire
    ContBancar c6(c2);
    c1 = c2;
    c1 = c1;
    cout << "Copie: " << c6 << endl;
    cout << "Dupa atribuire si autoatribuire: " << c1 << endl;

    // 5. Test automat pentru >>. Pentru citire de la tastatura, inlocuiti
    // cele doua linii urmatoare cu: cin >> c2;
    istringstream date("Miruna Ionescu\n800.75\n");
    date >> c2;
    cout << "Dupa citire: " << c2 << endl;
    cout << "Copiile au ramas independente:" << endl << c6 << endl << c1 << endl;

    // 6. Date invalide. Nici numele, nici soldul nu trebuie sa se schimbe.
    istringstream soldNegativ("Alt Nume\n-90\n");
    istringstream numeGol("\n200\n");
    istringstream soldGresit("Alt Nume\n300abc\n");
    if (!(soldNegativ >> c2)) cout << "Sold negativ respins." << endl;
    if (!(numeGol >> c2)) cout << "Nume gol respins." << endl;
    if (!(soldGresit >> c2)) cout << "Sold incorect respins." << endl;
    cout << "Contul pastrat: " << c2 << endl;

    // 7. Destructorul se apeleaza la iesirea din bloc.
    {
        ContBancar temporar("Test destructor", 10);
        cout << temporar << endl;
    }
    return 0;
}