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

    // 1. Constructor implicit
    Angajat() : codAngajat(0) {
        this->nume = new char[strlen("Necunoscut") + 1];
        strcpy(this->nume, "Necunoscut");
        this->salariu = 0;
    }

    // 2. Constructor cu 3 parametri
    Angajat(int cod, const char* nume, float salariu)
        : codAngajat(cod) {

        this->nume = new char[strlen(nume) + 1];
        strcpy(this->nume, nume);

        this->salariu = salariu;
    }

    // 3. Constructor de copiere
    Angajat(const Angajat& a) : codAngajat(a.codAngajat) {

        this->nume = new char[strlen(a.nume) + 1];
        strcpy(this->nume, a.nume);

        this->salariu = a.salariu;
    }

    // 4. Getter pentru cod
    int getCodAngajat() const {
        return this->codAngajat;
    }

    // 5. Setter pentru nume
    void setNume(const char* numeNou) {

        if (numeNou != nullptr) {

            char* copie = new char[strlen(numeNou) + 1];
            strcpy(copie, numeNou);

            delete[] this->nume;
            this->nume = copie;
        }
    }

    // 6. Operator =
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

    // 7. Operator ++ prefixat
    Angajat& operator++() {
        this->salariu += 100;
        return *this;
    }

    // 8. Operator () 
    void operator()(const char* numeNou) {
        this->setNume(numeNou);
    }

    // 9. Metoda de afisare
    void afisare() {
        cout << "Cod angajat: " << this->codAngajat << endl;
        cout << "Nume: " << this->nume << endl;
        cout << "Salariu: " << this->salariu << endl;
        cout << "-------------------" << endl;
    }

    // 10. Destructor
    ~Angajat() {
        delete[] this->nume;
        this->nume = nullptr;
    }
};

int main() {

    // Constructor implicit
    Angajat a1;

    cout << "Angajat implicit:" << endl;
    a1.afisare();

    // Constructor cu 3 parametri
    Angajat a2(101, "Andrei Popescu", 4500);

    cout << "\nAngajat cu parametri:" << endl;
    a2.afisare();

    // Getter
    cout << "Codul angajatului: "
         << a2.getCodAngajat() << endl;

    // Setter
    a2.setNume("Andrei Ionescu");

    cout << "\nDupa modificarea numelui:" << endl;
    a2.afisare();

    // Operator ++
    ++a2;

    cout << "\nDupa operatorul ++:" << endl;
    a2.afisare();

    // Operator ()
    a2("Alexandru Pop");

    cout << "\nDupa operatorul ():" << endl;
    a2.afisare();

    // Un al treilea obiect
    Angajat a3(202, "Maria", 3000);

    cout << "\nAngajatul a3 initial:" << endl;
    a3.afisare();

    // Operator =
    a3 = a2;

    cout << "\nDupa atribuirea a3 = a2:" << endl;
    a3.afisare();

    return 0;
}
