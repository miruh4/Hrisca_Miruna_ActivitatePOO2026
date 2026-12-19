#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <iomanip>
#include <cmath>
using namespace std;

class Parfum {
private:
    static int numarParfumuri;
    const int idParfum;
    char* denumire;
    double pret;

public:
    Parfum() : idParfum(++numarParfumuri) {
        this->denumire = new char[strlen("Anonim") + 1];
        strcpy(this->denumire, "Anonim");
        this->pret = 0;
    }

    Parfum(const char* nume, double pret) : idParfum(++numarParfumuri) {
        if (nume == nullptr || strlen(nume) == 0) {
            nume = "Anonim";
        }
        this->denumire = new char[strlen(nume) + 1];
        strcpy(this->denumire, nume);
        if (isfinite(pret) && pret >= 0) {
            this->pret = pret;
        }
        else {
            this->pret = 0;
        }
    }

    ~Parfum() {
        delete[] this->denumire;
    }

    Parfum(const Parfum& p) : idParfum(++numarParfumuri) {
        this->denumire = new char[strlen(p.denumire) + 1];
        strcpy(this->denumire, p.denumire);
        this->pret = p.pret;
    }

    Parfum& operator=(const Parfum& p) {
        if (this != &p) {
            // Alocam inainte de a elibera denumirea veche.
            char* copie = new char[strlen(p.denumire) + 1];
            strcpy(copie, p.denumire);
            delete[] this->denumire;
            this->denumire = copie;
            this->pret = p.pret;
        }
        return *this;
    }

    friend ostream& operator<<(ostream& out, const Parfum& p) {
        ios::fmtflags formatInitial = out.flags();
        streamsize precizieInitiala = out.precision();
        out << "ID " << p.idParfum << " | " << p.denumire
            << " | " << fixed << setprecision(2) << p.pret << " lei";
        out.flags(formatInitial);
        out.precision(precizieInitiala);
        return out;
    }

    // Prefixat: crestem pretul si returnam obiectul actualizat.
    Parfum& operator++() {
        this->pret *= 1.05;
        return *this;
    }

    // Postfixat: pastram pretul vechi intr-o copie independenta.
    Parfum operator++(int) {
        Parfum copie(*this);
        ++(*this);
        return copie;
    }

    bool operator<(const Parfum& p) const {
        return this->pret < p.pret;
    }
};

int Parfum::numarParfumuri = 0;

int main() {
    Parfum p1;
    Parfum p2("Iris", 200);
    Parfum p3(nullptr, 70);
    Parfum p4("", -20);
    cout << "Implicit: " << p1 << endl;
    cout << "Cu parametri: " << p2 << endl;
    cout << "Nume nul: " << p3 << endl;
    cout << "Nume gol si pret negativ: " << p4 << endl;

    Parfum p5(p2);
    cout << "Copie: " << p5 << endl;
    p1 = p2;
    cout << "Dupa p1 = p2: " << p1 << endl;
    p1 = p1;
    cout << "Dupa autoatribuire: " << p1 << endl;

    cout << "Rezultat ++p2: " << ++p2 << endl;
    Parfum vechi = p2++;
    cout << "Rezultat p2++: " << vechi << endl;
    cout << "Pret actualizat: " << p2 << endl;

    cout << "p1 < p2 (1 = da): " << (p1 < p2) << endl;
    cout << "p1 < p5 (preturi egale): " << (p1 < p5) << endl;

    // Inlocuim denumirea sursei. Ambele copii trebuie sa ramana Iris.
    p2 = p3;
    cout << "Sursa schimbata: " << p2 << endl;
    cout << "Copii independente: " << p1 << " / " << p5 << endl;
    return 0; // Destructorii obiectelor locale se apeleaza automat.
}
