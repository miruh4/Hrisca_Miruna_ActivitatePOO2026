#include <iostream>
#include <string>
#include <exception>
using namespace std;

class Magazin {
private:
    static int numarMagazine;
    const int idMagazin;
    string denumire;
    int nrZile;
    double* vanzari;

public:
    Magazin() : idMagazin(++numarMagazine) {
        this->denumire = "Anonim";
        this->nrZile = 0;
        this->vanzari = nullptr;
    }

    Magazin(string nume, int nr, const double* valori)
        : idMagazin(++numarMagazine) {
        this->denumire = nume.empty() ? "Anonim" : nume;
        this->nrZile = 0;
        this->vanzari = nullptr;

        if (nr > 0 && valori != nullptr) {
            this->nrZile = nr;
            this->vanzari = new double[nr];
            for (int i = 0; i < nr; i++) {
                this->vanzari[i] = valori[i] >= 0 ? valori[i] : 0;
            }
        }
    }

    ~Magazin() {
        delete[] this->vanzari;
    }

    Magazin(const Magazin& m) : idMagazin(++numarMagazine) {
        this->denumire = m.denumire;
        this->nrZile = m.nrZile;
        this->vanzari = nullptr;
        if (this->nrZile > 0) {
            this->vanzari = new double[this->nrZile];
            for (int i = 0; i < this->nrZile; i++) {
                this->vanzari[i] = m.vanzari[i];
            }
        }
    }

    Magazin& operator=(const Magazin& m) {
        if (this != &m) {
            this->denumire = m.denumire;
            double* copie = nullptr;
            if (m.nrZile > 0) {
                copie = new double[m.nrZile];
                for (int i = 0; i < m.nrZile; i++) {
                    copie[i] = m.vanzari[i];
                }
            }
            delete[] this->vanzari;
            this->vanzari = copie;
            this->nrZile = m.nrZile;
        }
        return *this;
    }

    friend ostream& operator<<(ostream& out, const Magazin& m) {
        out << "ID " << m.idMagazin << " | " << m.denumire
            << " | Zile: " << m.nrZile << " | Vanzari: ";
        if (m.nrZile == 0) {
            out << "fara date";
        }
        for (int i = 0; i < m.nrZile; i++) {
            if (i > 0) out << ", ";
            out << m.vanzari[i] << " lei";
        }
        return out;
    }

    // Referinta permite atat citirea, cat si scrierea prin m[pozitie].
    double& operator[](int index) {
        if (index >= 0 && index < this->nrZile) {
            return this->vanzari[index];
        }
        throw exception();
    }

    double operator()() const {
        double suma = 0;
        for (int i = 0; i < this->nrZile; i++) {
            suma += this->vanzari[i];
        }
        return suma;
    }

    bool operator>(const Magazin& m) const {
        // Apelam operatorul functie pentru fiecare obiect.
        return (*this)() > m();
    }
};

int Magazin::numarMagazine = 0;

int main() {
    Magazin m1;
    double valori[] = {100, 200, 300};
    Magazin m2("Magazin Centru", 3, valori);
    valori[0] = 999; // m2 trebuie sa pastreze suma initiala de 100.
    cout << m1 << endl << m2 << endl;

    double date[] = {80, -5};
    Magazin m3("", 2, date);
    Magazin m4("Nord", 2, nullptr);
    Magazin m5("Sud", -1, date);
    cout << m3 << endl << m4 << endl << m5 << endl;

    Magazin m6(m2); // Constructor de copiere
    m3 = m2;        // Atribuire intre vectori de dimensiuni diferite
    m3 = m3;
    cout << "Prima zi: " << m2[0] << endl;
    cout << "Total initial: " << m2() << endl;
    m2[1] = 450;
    cout << "Sursa modificata: " << m2 << endl;
    cout << "Copie prin constructor: " << m6 << endl;
    cout << "Copie prin atribuire: " << m3 << endl;
    cout << "Total nou: " << m2() << endl;
    cout << "Total copie: " << m6() << endl;
    cout << "m2 > m6: " << (m2 > m6) << endl;
    cout << "m3 > m6: " << (m3 > m6) << endl;

    try {
        cout << m2[3] << endl;
    }
    catch (const exception&) {
        cout << "Index invalid. Pozitiile valide sunt 0, 1 si 2." << endl;
    }

    m3 = m1; // Elibereaza vectorul vechi.
    Magazin m7(m1);
    cout << "Atribuire din magazin gol: " << m3 << endl;
    cout << "Copie fara date: " << m7 << " | Total: " << m7() << endl;
    return 0; // Destructorii se apeleaza automat.
}