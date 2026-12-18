#ifndef PERSONNE_CPP
#define PERSONNE_CPP

#include <iostream>
#include <string>

using namespace std;

class Personne {
protected:
    static int incr;
    int identifiant;
    string nom;
    string prenom;
    string email;
    string motDePasse;

public:
    Personne(const string& nom, const string& prenom,
             const string& email, const string& mdp) {
        this->identifiant = ++incr;
        this->nom = nom;
        this->prenom = prenom;
        this->email = email;
        this->motDePasse = mdp;
    }

    virtual ~Personne() {}

    int getIdentifiant() const { return identifiant; }
    string getNom() const { return nom; }
    string getPrenom() const { return prenom; }
    string getEmail() const { return email; }

    bool seConnecter(const string& emailSaisi, const string& mdpSaisi) const {
        return (email == emailSaisi && motDePasse == mdpSaisi);
    }

    virtual void afficher() const {
        cout << "ID: " << identifiant << " | " << prenom << " " << nom
             << " | Email: " << email;
    }
};
int Personne::incr = 0;
#endif