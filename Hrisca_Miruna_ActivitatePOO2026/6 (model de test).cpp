#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<iomanip>
using namespace std;

class Actiune {
private:
    static int numarActiuni;
    const int idActiune;
    char* simbolBursier;
    double pretCurent;

public:

    // 1. Constructor fara parametri
    Actiune() : idActiune(++numarActiuni) {

        this->simbolBursier = new char[strlen("ANONIMA") + 1];
        strcpy(this->simbolBursier, "ANONIMA");

        this->pretCurent = 0;
    }

    // 2. Constructor cu parametri
    Actiune(const char* simbol, double pret)
        : idActiune(++numarActiuni) {

        // Validare simbol
        if (simbol != nullptr && strlen(simbol) > 0) {
            this->simbolBursier = new char[strlen(simbol) + 1];
            strcpy(this->simbolBursier, simbol);
        }
        else {
            this->simbolBursier = new char[strlen("ANONIMA") + 1];
            strcpy(this->simbolBursier, "ANONIMA");
        }

        // Validare pret
        if (pret >= 0) {
            this->pretCurent = pret;
        }
        else {
            this->pretCurent = 0;
        }
    }

    // 3. Destructor
    ~Actiune() {
        delete[] this->simbolBursier;
        this->simbolBursier = nullptr;
    }

    // 4. Constructor de copiere
    Actiune(const Actiune& a)
        : idActiune(++numarActiuni) {

        this->simbolBursier =
            new char[strlen(a.simbolBursier) + 1];

        strcpy(this->simbolBursier, a.simbolBursier);

        this->pretCurent = a.pretCurent;
    }

    // 5. Operator =
    Actiune& operator=(const Actiune& a) {

        if (this != &a) {

            char* copie =
                new char[strlen(a.simbolBursier) + 1];

            strcpy(copie, a.simbolBursier);

            delete[] this->simbolBursier;

            this->simbolBursier = copie;
            this->pretCurent = a.pretCurent;
        }

        return *this;
    }

    // 6. Operator <<
    friend ostream& operator<<(ostream& out, const Actiune& a) {

        out << "ID actiune: " << a.idActiune << endl;
        out << "Simbol bursier: " << a.simbolBursier << endl;
        out << "Pret curent: "
            << fixed << setprecision(2)
            << a.pretCurent << " lei" << endl;

        return out;
    }

    // 7. Operator ++ prefixat
    Actiune& operator++() {

        this->pretCurent = this->pretCurent * 1.01;

        return *this;
    }

    // 8. Operator ++ postfixat
    Actiune operator++(int) {

        Actiune copie(*this);

        this->pretCurent = this->pretCurent * 1.01;

        return copie;
    }

    // 9. Operator >
    bool operator>(const Actiune& a) const {

        return this->pretCurent > a.pretCurent;
    }

    // Getter pentru ID
    int getIdActiune() const {
        return this->idActiune;
    }

    // Getter pentru pret
    double getPretCurent() const {
        return this->pretCurent;
    }

    // Getter static pentru numarul de actiuni create
    static int getNumarActiuni() {
        return numarActiuni;
    }
};

// Initializarea atributului static
int Actiune::numarActiuni = 0;


int main() {

    // 1. Testarea constructorului fara parametri
    Actiune a1;

    cout << "ACTIUNE IMPLICITA:" << endl;
    cout << a1 << endl;


    // 2. Testarea constructorului cu parametri
    Actiune a2("AAPL", 185.50);

    cout << "ACTIUNE CU PARAMETRI:" << endl;
    cout << a2 << endl;


    // 3. Testarea validarilor
    Actiune a3("", -50);

    cout << "ACTIUNE CU PARAMETRI INVALIDI:" << endl;
    cout << a3 << endl;


    // 4. Testarea constructorului de copiere
    Actiune a4(a2);

    cout << "ACTIUNE COPIATA:" << endl;
    cout << a4 << endl;


    // 5. Testarea operatorului =
    Actiune a5("TSLA", 250);

    cout << "ACTIUNE INAINTE DE ATRIBUIRE:" << endl;
    cout << a5 << endl;

    a5 = a2;

    cout << "ACTIUNE DUPA ATRIBUIRE:" << endl;
    cout << a5 << endl;


    // Testarea auto-atribuirii
    a5 = a5;

    cout << "DUPA AUTO-ATRIBUIRE:" << endl;
    cout << a5 << endl;


    // 6. Testarea operatorului ++ prefixat
    cout << "INAINTE DE ++a2:" << endl;
    cout << a2 << endl;

    ++a2;

    cout << "DUPA ++a2:" << endl;
    cout << a2 << endl;


    // 7. Testarea operatorului ++ postfixat
    cout << "INAINTE DE a2++:" << endl;
    cout << a2 << endl;

    Actiune a6 = a2++;

    cout << "VALOAREA VECHE (COPIA):" << endl;
    cout << a6 << endl;

    cout << "VALOAREA NOUA A LUI a2:" << endl;
    cout << a2 << endl;


    // 8. Testarea operatorului >
    Actiune a7("MSFT", 420);

    if (a7 > a2) {
        cout << "Actiunea MSFT are pretul mai mare." << endl;
    }
    else {
        cout << "Actiunea a2 are pretul mai mare sau egal." << endl;
    }


    // 9. Testarea getterelor
    cout << "\nID-ul actiunii a2: "
         << a2.getIdActiune() << endl;

    cout << "Pretul actiunii a2: "
         << a2.getPretCurent() << endl;


    // 10. Testarea atributului static
    cout << "\nNumarul total de actiuni create: "
         << Actiune::getNumarActiuni() << endl;


    return 0;
}
