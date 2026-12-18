#ifndef GESTIONUTILISATEURS_CPP
#define GESTIONUTILISATEURS_CPP

#include "Personne.cpp"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class GestionUtilisateurs {
private:
    vector<Personne*> utilisateurs; // Agrégation 1 - * avec Personne

public:
    bool ajouterUtilisateur(Personne* p) {
        if (p == nullptr) return false;

        for (const auto* u : utilisateurs) {
            if (u->getIdentifiant() == p->getIdentifiant() || u->getEmail() == p->getEmail()) {
                cout << "Ajout refuse : ID (" << p->getIdentifiant()
                     << ") ou email (" << p->getEmail() << ") deja existant." << endl;
                return false;
            }
        }
        utilisateurs.push_back(p);
        return true;
    }

    bool supprimerUtilisateur(int id) {
        for (auto it = utilisateurs.begin(); it != utilisateurs.end(); ++it) {
            if ((*it)->getIdentifiant() == id) {
                utilisateurs.erase(it);
                return true;
            }
        }
        return false;
    }

    Personne* rechercher(int id) const {
        for (auto* u : utilisateurs) {
            if (u->getIdentifiant() == id) {
                return u;
            }
        }
        return nullptr;
    }

    bool connecter(const string& email, const string& mdp) const {
        for (const auto* u : utilisateurs) {
            if (u->seConnecter(email, mdp)) {
                cout << "Connexion reussie pour " << u->getPrenom() << " " << u->getNom() << "." << endl;
                return true;
            }
        }
        cout << "Echec de connexion : identifiants incorrects (" << email << ")." << endl;
        return false;
    }

    void afficherTous() const {
        cout << "\n=== Liste des utilisateurs (Polymorphisme) ===" << endl;
        for (const auto* u : utilisateurs) {
            u->afficher();
        }
    }
};

#endif