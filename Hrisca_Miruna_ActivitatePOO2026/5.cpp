#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
using namespace std;

class Angajat {
private:
    char* nume;
    const int codAngajat;
    float salariu;

public:

    // Constructor implicit
    Angajat() : codAngajat(0) {
        this->nume = new char[strlen("Necunoscut") + 1];
        strcpy(this->nume, "Necunoscut");

        this->salariu = 0;
    }

    // Constructor cu 3 parametri
    Angajat(int cod, const char* nume, float salariu)
        : codAngajat(cod) {

        this->nume = new char[strlen(nume) + 1];
        strcpy(this->nume, nume);

        this->salariu = salariu;
    }

    // Constructor de copiere
    Angajat(const Angajat& a) : codAngajat(a.codAngajat) {

        this->nume = new char[strlen(a.nume) + 1];
        strcpy(this->nume, a.nume);

        this->salariu = a.salariu;
    }

    // Getter pentru cod
    int getCodAngajat() const {
        return this->codAngajat;
    }

    // Setter pentru nume
    void setNume(const char* numeNou) {
        if (numeNou != nullptr) {
            char* copie = new char[strlen(numeNou) + 1];
            strcpy(copie, numeNou);

            delete[] this->nume;
            this->nume = copie;
        }
    }

    // Operator =
    Angajat& operator=(const Angajat& a) {

        if (this != &a) {

            char* copie = new char[strlen(a.nume) + 1];
            strcpy(copie, a.nume);

            delete[] this->nume;
            this->nume = copie;

            this->salariu = a.salariu;
        }

        return *this;
    }

    // Operator ++ prefixat
    Angajat& operator++() {
        this->salariu += 100;
        return *this;
    }

    // Operator () pentru modificarea numelui
    void operator()(const char* numeNou) {
        this->setNume(numeNou);
    }

    // Metoda de afisare
    void afisare() {
        cout << "Cod angajat: " << this->codAngajat << endl;
        cout << "Nume: " << this->nume << endl;
        cout << "Salariu: " << this->salariu << endl;
        cout << "-------------------" << endl;
    }

    // Destructor
    ~Angajat() {
        delete[] this->nume;
        this->nume = nullptr;
    }
};

int main() {

    Angajat a1;

    cout << "Angajat implicit:" << endl;
    a1.afisare();

    Angajat a2(101, "Andrei Popescu", 4500);

    cout << "\nAngajat cu parametri:" << endl;
    a2.afisare();

    cout << "Codul angajatului: "
         << a2.getCodAngajat() << endl;

    a2.setNume("Andrei Ionescu");

    cout << "\nDupa modificarea numelui:" << endl;
    a2.afisare();

    ++a2;

    cout << "\nDupa operatorul ++:" << endl;
    a2.afisare();

    a2("Alexandru Pop");

    cout << "\nDupa operatorul ():" << endl;
    a2.afisare();

    Angajat a3(202, "Maria", 3000);

    cout << "\nAngajatul a3 initial:" << endl;
    a3.afisare();

    a3 = a2;

    cout << "\nDupa atribuirea a3 = a2:" << endl;
    a3.afisare();

    return 0;
}
