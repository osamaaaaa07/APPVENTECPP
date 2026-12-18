#ifndef ADMIN_CPP
#define ADMIN_CPP

#include "Personne.cpp"
#include "Stock.cpp"
#include "Produit.cpp"
#include <iostream>

using namespace std;

class Admin : virtual public Personne {
protected:
    int niveauAcces;
    Stock* stockGere; // Association <<gere>> (1 - 1)

public:
    Admin(const string& nom, const string& prenom,
          const string& email, const string& mdp,
          int niveauAcces, Stock* stock = nullptr)
        : Personne(nom, prenom, email, mdp) {
        this->niveauAcces = niveauAcces;
        this->stockGere = stock;
    }

    int getNiveauAcces() const { return niveauAcces; }
    void setStockGere(Stock* stock) { stockGere = stock; }
    Stock* getStockGere() const { return stockGere; }

    void ajouterProduit(const Produit& p) {
        if (stockGere) {
            stockGere->ajouter(p);
            cout << "[Admin " << nom << "] Produit ajoute : " << p.getNom() << endl;
        }
    }

    void supprimerProduit(int codeProduit) {
        if (stockGere) {
            if (stockGere->supprimer(codeProduit)) {
                cout << "[Admin " << nom << "] Produit #" << codeProduit << " supprime." << endl;
            } else {
                cout << "[Admin " << nom << "] Produit #" << codeProduit << " introuvable." << endl;
            }
        }
    }

    void verifierStock() const {
        if (stockGere) {
            cout << "[Admin " << nom << "] Verification du stock :" << endl;
            stockGere->afficherTout();
        }
    }

    void afficher() const override {
        cout << "[Admin] ";
        Personne::afficher();
        cout << " | Niveau d'acces: " << niveauAcces << endl;
    }
};

#endif