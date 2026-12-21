/*
Un retailer pregateste vitrinele pentru o campanie. Echipa de Visual
Merchandising doreste sa compare valoarea produselor expuse in doua
vitrine si sa poata actualiza pretul unui produs dupa pozitia lui.

1p    Solutia trebuie sa compileze. O eroare de compilare duce la nota 1.
      Testati toate metodele si functiile in main(). Cerintele netestate,
      cu scurgeri de memorie sau cu o copiere superficiala primesc 0p.
0.5p  Definiti enum Zona { INTRARE = 1, INTERIOR = 2 } si clasa Vitrina.
      Atribute private: nrVitrine (int static), id (int constant),
      zona (Zona), nrProduse (int) si preturi (float* alocat dinamic).
1p    Implementati constructorul implicit (INTERIOR, fara produse) si
      constructorul cu zona, numar si vector. La numar nepozitiv sau
      vector nul creati o vitrina goala. Inlocuiti preturile negative
      cu 0. Fiecare obiect nou, inclusiv copia, primeste un ID unic.
1p    Implementati constructorul de copiere profunda.
1p    Supraincarcati = cu protectie la autoatribuire. Pastrati ID-ul.
0.5p  Implementati destructorul.
1p    Supraincarcati << ca functie friend pentru afisarea tuturor
      datelor vitrinei, inclusiv zona in cuvinte si lista preturilor.
1p    Supraincarcati [] pentru citirea si modificarea pretului de la
      indexul dat. Aruncati o exceptie cand indexul este invalid.
1p    Implementati conversia explicita la int pentru numarul de produse.
1p    Supraincarcati () pentru a calcula valoarea totala a produselor.
1p    Implementati functia externa friend diferentaValori(v1, v2) care
      returneaza diferenta absoluta dintre totalurile celor doua vitrine.
*/

#include <iostream>
#include <exception>
using namespace std;

enum Zona { INTRARE = 1, INTERIOR = 2 };

class Vitrina {
private:
    static int nrVitrine;
    const int id;
    Zona zona;
    int nrProduse;
    float* preturi;

    // Calcul comun pentru operatorul () si functia friend.
    double total() const {
        double suma = 0;
        for (int i = 0; i < this->nrProduse; i++) {
            suma += this->preturi[i];
        }
        return suma;
    }

public:
    Vitrina() : id(++nrVitrine) {
        this->zona = INTERIOR;
        this->nrProduse = 0;
        this->preturi = nullptr;
    }

    Vitrina(Zona zona, int nr, const float* valori) : id(++nrVitrine) {
        this->zona = zona;
        this->nrProduse = 0;
        this->preturi = nullptr;
        if (nr > 0 && valori != nullptr) {
            this->nrProduse = nr;
            this->preturi = new float[nr];
            for (int i = 0; i < nr; i++) {
                this->preturi[i] = valori[i] >= 0 ? valori[i] : 0;
            }
        }
    }

    Vitrina(const Vitrina& v) : id(++nrVitrine) {
        this->zona = v.zona;
        this->nrProduse = v.nrProduse;
        this->preturi = nullptr;
        if (v.nrProduse > 0) {
            this->preturi = new float[v.nrProduse];
            for (int i = 0; i < v.nrProduse; i++) {
                this->preturi[i] = v.preturi[i];
            }
        }
    }

    Vitrina& operator=(const Vitrina& v) {
        if (this != &v) {
            float* copie = nullptr;
            if (v.nrProduse > 0) {
                copie = new float[v.nrProduse];
                for (int i = 0; i < v.nrProduse; i++) {
                    copie[i] = v.preturi[i];
                }
            }
            delete[] this->preturi;
            this->preturi = copie;
            this->nrProduse = v.nrProduse;
            this->zona = v.zona;
        }
        return *this;
    }

    ~Vitrina() {
        delete[] this->preturi;
    }

    friend ostream& operator<<(ostream& out, const Vitrina& v) {
        out << "ID " << v.id << " | ";
        if (v.zona == INTRARE) out << "Intrare";
        else out << "Interior";
        out << " | Produse: " << v.nrProduse << " | Preturi: ";
        if (v.nrProduse == 0) out << "fara produse";
        for (int i = 0; i < v.nrProduse; i++) {
            if (i > 0) out << ", ";
            out << v.preturi[i] << " lei";
        }
        return out;
    }

    // Referinta permite inclusiv v[0] = 100.
    float& operator[](int index) {
        if (index >= 0 && index < this->nrProduse) {
            return this->preturi[index];
        }
        throw exception();
    }

    // Nu scriem int inainte de operator int().
    explicit operator int() const {
        return this->nrProduse;
    }

    double operator()() const {
        return this->total();
    }

    friend double diferentaValori(const Vitrina& a, const Vitrina& b);
};

// Functia nu este metoda. Nu scriem Vitrina:: si nici friend aici.
// Declaratia friend ii permite sa apeleze metoda privata total().
double diferentaValori(const Vitrina& a, const Vitrina& b) {
    double diferenta = a.total() - b.total();
    if (diferenta < 0) return -diferenta;
    return diferenta;
}

int Vitrina::nrVitrine = 0;

int main() {
    Vitrina v1;
    float preturi[] = {100, 150, 200};
    Vitrina v2(INTRARE, 3, preturi);
    preturi[0] = 999; // v2 pastreaza 100.
    cout << v1 << endl << v2 << endl;

    Vitrina v3(v2);  // Constructor de copiere, ID nou
    v1 = v2;         // Atribuire, ID pastrat
    v1 = v1;
    cout << "Numar produse: " << int(v2) << endl;
    cout << "Total initial: " << v2() << " lei" << endl;
    cout << "Al doilea pret: " << v2[1] << " lei" << endl;
    v2[1] = 180;
    cout << "Original: " << v2 << endl;
    cout << "Copie: " << v3 << endl;
    cout << "Atribuire: " << v1 << endl;
    cout << "Total nou: " << v2() << " lei" << endl;
    cout << "Diferenta: " << diferentaValori(v2, v3) << " lei" << endl;
    cout << "Ordine inversa: " << diferentaValori(v3, v2) << " lei" << endl;

    try {
        cout << v2[3] << endl;
    }
    catch (const exception&) {
        cout << "Index invalid. Sunt permise pozitiile 0, 1 si 2." << endl;
    }

    float date[] = {-15, 70};
    Vitrina v4(INTERIOR, 2, date);
    Vitrina v5(INTRARE, 2, nullptr);
    Vitrina v6(INTERIOR, -1, date);
    cout << v4 << endl << v5 << endl << v6 << endl;
    v1 = v5;
    Vitrina v7(v1);
    cout << "Copie goala: " << v7 << " | Total: " << v7() << endl;
    return 0; // Destructorii se apeleaza automat.
}


