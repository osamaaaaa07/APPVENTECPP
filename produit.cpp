#ifndef PRODUIT_CPP
#define PRODUIT_CPP

#include <iostream>
#include <string>

using namespace std;

class Produit {
private:
    int code;
    string nom;
    double prix;
    int quantite;

public:
    Produit(int code, const string& nom, double prix, int quantite) {
        this->code = code;
        this->nom = nom;
        this->prix = prix;
        this->quantite = quantite;
    }

    int getCode() const { return code; }
    string getNom() const { return nom; }
    double getPrix() const { return prix; }
    int getQuantite() const { return quantite; }

    void setQuantite(int q) {
        if (q >= 0) quantite = q;
    }

    void diminuerStock(int q) {
        if (q > 0 && q <= quantite) {
            quantite -= q;
        }
    }

    void afficher() const {
        cout << "[Produit #" << code << "] " << nom
             << " | Prix : " << prix << " DH"
             << " | Stock : " << quantite << endl;
    }
};

#endif