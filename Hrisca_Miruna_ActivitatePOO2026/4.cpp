#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
using namespace std;

class Masina {
private:
    char* marca;
    const int idMasina;
    float pret;

public:

    // Constructor cu 2 parametri
    Masina(int id, const char* marca) : idMasina(id) {
        this->marca = new char[strlen(marca) + 1];
        strcpy(this->marca, marca);

        this->pret = 0;
    }

    // Constructor de copiere - copiere profunda
    Masina(const Masina& m) : idMasina(m.idMasina) {
        this->marca = new char[strlen(m.marca) + 1];
        strcpy(this->marca, m.marca);

        this->pret = m.pret;
    }

    // Getter pentru atributul constant
    int getIdMasina() const {
        return this->idMasina;
    }

    // Setter pentru marca
    void setMarca(const char* marcaNoua) {
        if (marcaNoua != nullptr) {
            char* copie = new char[strlen(marcaNoua) + 1];
            strcpy(copie, marcaNoua);

            delete[] this->marca;
            this->marca = copie;
        }
    }

    // Operator +=
    void operator+=(float suma) {
        this->pret += suma;
    }

    // Operator !
    bool operator!() {
        return this->pret == 0;
    }

    // Metoda de afisare
    void afisare() {
        cout << "ID masina: " << this->idMasina << endl;
        cout << "Marca: " << this->marca << endl;
        cout << "Pret: " << this->pret << endl;
        cout << "-------------------" << endl;
    }

    // Destructor
    ~Masina() {
        delete[] this->marca;
        this->marca = nullptr;
    }
};

int main() {

    Masina m1(101, "BMW");

    cout << "Masina initiala:" << endl;
    m1.afisare();

    cout << "ID-ul masinii: "
         << m1.getIdMasina() << endl;

    m1.setMarca("Mercedes");

    cout << "\nDupa modificarea marcii:" << endl;
    m1.afisare();

    m1 += 15000;

    cout << "\nDupa adaugarea sumei:" << endl;
    m1.afisare();

    if (!m1) {
        cout << "Masina are un pret diferit de zero." << endl;
    }
    else {
        cout << "Masina are pretul zero." << endl;
    }

    Masina m2(m1);

    cout << "\nMasina copiata:" << endl;
    m2.afisare();

    return 0;
}
