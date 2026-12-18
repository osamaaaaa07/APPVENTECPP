#ifndef AGENTCOMMERCIAL_CPP
#define AGENTCOMMERCIAL_CPP

#include "Personne.cpp"
#include "Produit.cpp"
#include "Stock.cpp"
#include <iostream>
#include <vector>

using namespace std;

class AgentCommercial : virtual public Personne {
protected:
    double tauxCommission;
    double totalVentes;
    vector<Produit*> produitsVendus; // Association <<vend>> (* - *)

public:
    AgentCommercial(const string& nom, const string& prenom,
                    const string& email, const string& mdp,
                    double tauxCommission)
        : Personne(nom, prenom, email, mdp) {
        this->tauxCommission = tauxCommission;
        this->totalVentes = 0.0;
    }

    double getTauxCommission() const { return tauxCommission; }
    double getTotalVentes() const { return totalVentes; }
    const vector<Produit*>& getProduitsVendus() const { return produitsVendus; }

    bool vendre(Stock& stock, int codeProduit, int quantite) {
        Produit* p = stock.rechercherProduit(codeProduit);
        if (stock.vendre(codeProduit, quantite) && p != nullptr) {
            double montant = p->getPrix() * quantite;
            enregistrerVente(p, montant);
            return true;
        }
        return false;
    }

    void enregistrerVente(Produit* p, double montant) {
        totalVentes += montant;
        if (p != nullptr) {
            produitsVendus.push_back(p);
        }
        cout << "[Agent " << nom << "] Vente enregistree (" << montant << " DH)." << endl;
    }

    void suivreCommande(int codeProduit) const {
        cout << "[Agent " << nom << "] Suivi de commande pour le produit #" << codeProduit
             << " : Commande validee et en cours de preparation." << endl;
    }

    double calculerCommission(double montantVentes) const {
        return montantVentes * (tauxCommission / 100.0);
    }

    double calculerCommissionTotale() const {
        return calculerCommission(totalVentes);
    }

    void afficher() const override {
        cout << "[AgentCommercial] ";
        Personne::afficher();
        cout << " | Taux commission: " << tauxCommission << "%" << endl;
    }
};

#endif