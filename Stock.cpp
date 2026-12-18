#ifndef STOCK_CPP
#define STOCK_CPP

#include "Produit.cpp"
#include <iostream>
#include <vector>

using namespace std;

class Stock {
private:
    vector<Produit> produits; // Agrégation 1 - * avec Produit

public:
    void ajouter(const Produit& p) {
        produits.push_back(p);
    }

    bool supprimer(int code) {
        for (auto it = produits.begin(); it != produits.end(); ++it) {
            if (it->getCode() == code) {
                produits.erase(it);
                return true;
            }
        }
        return false;
    }

    Produit* rechercherProduit(int code) {
        for (auto& p : produits) {
            if (p.getCode() == code) {
                return &p;
            }
        }
        return nullptr;
    }

    void afficherTout() const {
        cout << "--- Etat du Stock ---" << endl;
        if (produits.empty()) {
            cout << "Aucun produit en stock." << endl;
            return;
        }
        for (const auto& p : produits) {
            p.afficher();
        }
    }

    bool vendre(int code, int quantite) {
        Produit* p = rechercherProduit(code);
        if (p == nullptr) {
            cout << "Vente refusee : produit #" << code << " introuvable." << endl;
            return false;
        }
        if (quantite <= 0 || quantite > p->getQuantite()) {
            cout << "Vente refusee : stock insuffisant pour " << p->getNom()
                 << " (demande: " << quantite << ", dispo: " << p->getQuantite() << ")." << endl;
            return false;
        }
        p->diminuerStock(quantite);
        cout << "Vente reussie : " << quantite << "x " << p->getNom()
             << " | Montant : " << (p->getPrix() * quantite) << " DH" << endl;
        return true;
    }
};

#endif