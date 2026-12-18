#ifndef RESPONSABLEMAGASIN_CPP
#define RESPONSABLEMAGASIN_CPP

#include "Admin.cpp"
#include "AgentCommercial.cpp"
#include "Stock.cpp"
#include <iostream>

using namespace std;

class ResponsableMagasin : public Admin, public AgentCommercial {
private:
    Stock* stockSupervise; // Association <<supervise>> (1 - 1)

public:
    ResponsableMagasin(const string& nom, const string& prenom,
                       const string& email, const string& mdp,
                       int niveauAcces, double tauxCommission, Stock* stock = nullptr)
        : Personne(nom, prenom, email, mdp),
          Admin(nom, prenom, email, mdp, niveauAcces, stock),
          AgentCommercial(nom, prenom, email, mdp, tauxCommission) {
        this->stockSupervise = stock;
    }

    void setStockSupervise(Stock* stock) {
        stockSupervise = stock;
        setStockGere(stock);
    }

    Stock* getStockSupervise() const {
        return stockSupervise;
    }

    void afficher() const override {
        cout << "[ResponsableMagasin] ";
        Personne::afficher();
        cout << " | Niveau d'acces: " << niveauAcces
             << " | Taux commission: " << tauxCommission << "%" << endl;
    }
};

#endif