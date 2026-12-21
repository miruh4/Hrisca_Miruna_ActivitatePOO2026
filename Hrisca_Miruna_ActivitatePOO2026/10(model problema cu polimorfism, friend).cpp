/*
Un magazin compara doua promotii alternative pentru acelasi produs.
Prima aplica o reducere procentuala, iar a doua scade o suma fixa.
Calculati pretul final in fiecare caz, fara a cumula reducerile.

1p    Solutia trebuie sa compileze. O eroare de compilare duce la nota 1.
      Testati in main() toate functiile si metodele. Cerintele netestate
      sau care produc scurgeri de memorie primesc 0p.
1p    Implementati clasa ExceptieCustom derivata din exception, care
      permite recuperarea mesajului de eroare prin metoda what().
1p    Definiti interfata IReducere cu metoda virtuala pura pretFinal()
      si destructor virtual.
1.5p  Definiti clasa abstracta Produs care implementeaza partial interfata.
      Atribute private: id (int constant), denumire (string), pret (double).
      Definiti si constanta statica PRET_MINIM = 1. Constructorul cu
      parametri arunca ExceptieCustom pentru un pret sub minim.
      Implementati getPret(), o metoda virtuala afisare(ostream&) si un
      destructor virtual. Produs lasa pretFinal() claselor derivate.
1.5p  Derivati public ProdusProcentual. Adaugati procentul reducerii,
      validati incadrarea in [0, 100] si redefiniti pretFinal si afisare.
1.5p  Derivati public ProdusCupon. Validati suma fixa in [0, pret] si
      redefiniti aceleasi metode. Folositi ExceptieCustom la erori.
1p    Supraincarcati << ca functie friend in Produs. Afisati datele de
      baza, reducerea specifica si pretul final folosind apeluri virtuale.
1.5p  In main(), creati un vector de pointeri Produs* cu ambele tipuri.
      Afisati ofertele si comparati preturile. Apelati pretFinal() si
      prin IReducere*. Testati exceptiile si eliberati memoria alocata.
*/

#include <iostream>
#include <string>
#include <exception>
#include <iomanip>
#include <cmath>
using namespace std;

class ExceptieCustom : public exception {
private:
    string mesaj;
public:
    ExceptieCustom(const char* text) : mesaj(text) {}

    const char* what() const noexcept override {
        return this->mesaj.c_str();
    }
};

class IReducere {
public:
    virtual double pretFinal() const = 0;
    virtual ~IReducere() {}
};

class Produs : public IReducere {
private:
    const int id;
    string denumire;
    double pret;

public:
    static const double PRET_MINIM;

    Produs(int id, string nume, double pret)
        : id(id), denumire(nume), pret(pret) {
        if (!isfinite(pret) || pret < PRET_MINIM) {
            throw ExceptieCustom("Pretul trebuie sa fie de cel putin 1 leu.");
        }
    }

    double getPret() const {
        return this->pret;
    }

    virtual void afisare(ostream& out) const {
        out << "ID " << this->id << " | " << this->denumire
            << " | Pret initial: " << this->pret << " lei";
    }

    // pretFinal() ramane virtuala pura, mostenita din IReducere.
    // Nu putem crea direct un obiect Produs.
    friend ostream& operator<<(ostream& out, const Produs& p) {
        p.afisare(out);
        out << " | Pret final: " << p.pretFinal() << " lei";
        return out;
    }

    virtual ~Produs() {}
};

const double Produs::PRET_MINIM = 1;

class ProdusProcentual : public Produs {
private:
    double procent;
public:
    ProdusProcentual(int id, string nume, double pret, double procent)
        : Produs(id, nume, pret), procent(procent) {
        if (!isfinite(procent) || procent < 0 || procent > 100) {
            throw ExceptieCustom("Procentul trebuie sa fie intre 0 si 100.");
        }
    }

    double pretFinal() const override {
        return this->getPret() * (1 - this->procent / 100.0);
    }

    void afisare(ostream& out) const override {
        Produs::afisare(out);
        out << " | Reducere: " << this->procent << "%";
    }
};

class ProdusCupon : public Produs {
private:
    double valoareCupon;
public:
    ProdusCupon(int id, string nume, double pret, double suma)
        : Produs(id, nume, pret), valoareCupon(suma) {
        if (!isfinite(suma) || suma < 0 || suma > this->getPret()) {
            throw ExceptieCustom("Cuponul trebuie sa fie intre 0 si pretul produsului.");
        }
    }

    double pretFinal() const override {
        return this->getPret() - this->valoareCupon;
    }

    void afisare(ostream& out) const override {
        Produs::afisare(out);
        out << " | Cupon: " << this->valoareCupon << " lei";
    }
};

int main() {
    cout << fixed << setprecision(2);
    Produs* oferte[2] = {nullptr, nullptr};
    try {
        oferte[0] = new ProdusProcentual(101, "Parfum Iris", 200, 15);
        oferte[1] = new ProdusCupon(102, "Parfum Iris", 200, 40);

        for (int i = 0; i < 2; i++) {
            // *oferte[i] este obiectul. oferte[i] este adresa lui.
            cout << *oferte[i] << endl;
        }

        cout << "Pret de baza: " << oferte[0]->getPret() << " lei" << endl;

        // Acelasi pointer la interfata apeleaza doua implementari diferite.
        IReducere* reducere = oferte[0];
        double pret1 = reducere->pretFinal();
        reducere = oferte[1];
        double pret2 = reducere->pretFinal();
        cout << "Prin interfata: " << pret1 << " si " << pret2 << " lei" << endl;

        if (pret1 < pret2) {
            cout << "Reducerea procentuala economiseste in plus "
                 << pret2 - pret1 << " lei." << endl;
        }
        else if (pret2 < pret1) {
            cout << "Cuponul economiseste in plus "
                 << pret1 - pret2 << " lei." << endl;
        }
        else {
            cout << "Ofertele au acelasi pret final." << endl;
        }
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    // Stergem o singura data fiecare obiect, inclusiv daca al doilea
    // constructor a esuat. Vectorul de pointeri este local.
    for (int i = 0; i < 2; i++) {
        delete oferte[i];
    }

    // Blocuri separate: o exceptie nu opreste testele urmatoare.
    try {
        ProdusProcentual p(103, "Test pret", 0, 10);
    }
    catch (const ExceptieCustom& e) {
        cout << e.what() << endl;
    }

    try {
        ProdusProcentual p(104, "Test procent", 100, 120);
    }
    catch (const ExceptieCustom& e) {
        cout << e.what() << endl;
    }

    try {
        ProdusCupon p(105, "Test cupon", 100, 110);
    }
    catch (const ExceptieCustom& e) {
        cout << e.what() << endl;
    }

    // Limitele sunt incluse. Pretul initial este valid, iar cel final poate fi 0.
    ProdusProcentual p1(106, "Test limita", 1, 100);
    ProdusCupon p2(107, "Test limita", 1, 1);
    cout << p1 << endl << p2 << endl;
    return 0;
}

