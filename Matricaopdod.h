#pragma once

class Matrica {
private:
    double** mat;
    int n;
    int m;
    char* naziv;

public:
    Matrica();                  // konstruktor bez parametara
    Matrica(int n, int m);      // konstruktor sa dimenzijama
    ~Matrica();

    Matrica& operator=(const Matrica& other); // operator dodele

    inline int getN() const { return n; }
    inline int getM() const { return m; }

    void setNaziv(const char* ime);
    void unos();
    void prikaz() const;

    double sumaReda(int r) const;
    double sumaKolone(int k) const;

    Matrica proizvod(const Matrica& druga) const;
    Matrica kroneker(const Matrica& druga) const;
};
