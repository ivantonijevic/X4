#include "Matrica.h"
#include <iostream>
#include <string.h>

using namespace std;

// Konstruktor bez parametara
Matrica::Matrica() {
    n = 20;
    m = 20;
    naziv = nullptr;

    mat = new double* [n];
    for (int i = 0; i < n; i++)
        mat[i] = new double[m]();
}

// Konstruktor sa dimenzijama
Matrica::Matrica(int n, int m) {
    this->n = n;
    this->m = m;
    naziv = nullptr;

    mat = new double* [n];
    for (int i = 0; i < n; i++)
        mat[i] = new double[m]();
}

// Destruktor
Matrica::~Matrica() {
    for (int i = 0; i < n; i++)
        delete[] mat[i];
    delete[] mat;

    delete[] naziv;
}

// Operator dodele
Matrica& Matrica::operator=(const Matrica& other) {
    if (this == &other) // provera samododele
        return *this;

    // Oslobađanje stare memorije
    for (int i = 0; i < n; i++)
        delete[] mat[i];
    delete[] mat;
    delete[] naziv;

    // Kopiranje dimenzija
    n = other.n;
    m = other.m;

    // Kopiranje imena
    if (other.naziv) {
        naziv = new char[strlen(other.naziv) + 1];
        strcpy_s(naziv, strlen(other.naziv) + 1, other.naziv);
    }
    else {
        naziv = nullptr;
    }

    // Kopiranje elemenata matrice
    mat = new double* [n];
    for (int i = 0; i < n; i++) {
        mat[i] = new double[m];
        for (int j = 0; j < m; j++)
            mat[i][j] = other.mat[i][j];
    }

    return *this;
}

// Setovanje imena matrice
void Matrica::setNaziv(const char* ime) {
    delete[] naziv;

    naziv = new char[strlen(ime) + 1];
    strcpy_s(naziv, strlen(ime) + 1, ime);
}

// Unos elemenata
void Matrica::unos() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            cout << "mat[" << i << "][" << j << "] = ";
            cin >> mat[i][j];
        }
}

// Prikaz matrice
void Matrica::prikaz() const {
    if (naziv)
        cout << "Matrica " << naziv << ":\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            cout << mat[i][j] << "   ";
        cout << endl;
    }
}

// Suma reda
double Matrica::sumaReda(int r) const {
    if (r < 0 || r >= n) {
        cout << "Greska: Neispravan indeks reda!" << endl;
        return 0;
    }
    double suma = 0;
    for (int j = 0; j < m; j++)
        suma += mat[r][j];
    return suma;
}

// Suma kolone
double Matrica::sumaKolone(int k) const {
    if (k < 0 || k >= m) {
        cout << "Greska: Neispravan indeks kolone!" << endl;
        return 0;
    }
    double suma = 0;
    for (int i = 0; i < n; i++)
        suma += mat[i][k];
    return suma;
}

// Proizvod matrica
Matrica Matrica::proizvod(const Matrica& b) const {
    if (m != b.n) {
        cout << "Greska: Dimenzije ne odgovaraju za proizvod!" << endl;
        return Matrica(); // vraća praznu 20x20 matricu
    }

    Matrica rez(n, b.m);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < b.m; j++) {
            rez.mat[i][j] = 0;
            for (int k = 0; k < m; k++)
                rez.mat[i][j] += mat[i][k] * b.mat[k][j];
        }

    return rez;
}

// Kronekerov proizvod
Matrica Matrica::kroneker(const Matrica& b) const {
    Matrica rez(n * b.n, m * b.m);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            for (int x = 0; x < b.n; x++)
                for (int y = 0; y < b.m; y++)
                    rez.mat[i * b.n + x][j * b.m + y] =
                    mat[i][j] * b.mat[x][y];

    return rez;
}
