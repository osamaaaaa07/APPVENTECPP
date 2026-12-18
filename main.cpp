#include <iostream>
#include "Produit.cpp"
#include "Stock.cpp"
#include "Personne.cpp"
#include "Admin.cpp"
#include "AgentCommercial.cpp"
#include "ResponsableMagasin.cpp"
#include "GestionUtilisateurs.cpp"

using namespace std;

int main() {
    Stock stockMagasin;
    GestionUtilisateurs gestionUsers;

    // 1. Creation des utilisateurs (1 Admin, 2 Agents Commerciaux, 1 Responsable)
    Admin* admin = new Admin("Alami", "Youssef", "admin@marjane.ma", "admin123", 3, &stockMagasin);
    AgentCommercial* agent1 = new AgentCommercial("Bennani", "Sara", "sara@marjane.ma", "sara123", 5.0);
    AgentCommercial* agent2 = new AgentCommercial("Idrissi", "Karim", "karim@marjane.ma", "karim123", 4.5);
    ResponsableMagasin* resp = new ResponsableMagasin("Tazi", "Nadia", "nadia@marjane.ma", "nadia123", 5, 6.0, &stockMagasin);

    // 2. Ajout a GestionUtilisateurs (et test d'unicite)
    gestionUsers.ajouterUtilisateur(admin);
    gestionUsers.ajouterUtilisateur(agent1);
    gestionUsers.ajouterUtilisateur(agent2);
    gestionUsers.ajouterUtilisateur(resp);

    // Test doublon refuse
    Admin* doublon = new Admin("Test", "Doublon", "admin@marjane.ma", "pass", 1, &stockMagasin);
    gestionUsers.ajouterUtilisateur(doublon);
    delete doublon;

    // 3. Affichage par polymorphisme via pointeurs Personne*
    gestionUsers.afficherTous();

    // 4. Tests de connexion (reussie et echouee)
    cout << "\n=== Tests de connexion ===" << endl;
    gestionUsers.connecter("sara@marjane.ma", "sara123");      // Correcte
    gestionUsers.connecter("sara@marjane.ma", "mauvais_mdp");  // Incorrecte

    // 5. Gestion du stock par l'administrateur
    cout << "\n=== Gestion du stock par l'Admin ===" << endl;
    admin->ajouterProduit(Produit(101, "Televiseur Samsung 55\"", 6500.0, 10));
    admin->ajouterProduit(Produit(102, "Machine a laver Bosch", 4200.0, 3));
    admin->ajouterProduit(Produit(103, "Cafetiere Nespresso", 1500.0, 15));
    admin->verifierStock();

    // 6. Ventes par l'agent commercial (reussie et refusee)
    cout << "\n=== Ventes par l'Agent Commercial ===" << endl;
    agent1->vendre(stockMagasin, 101, 2); // Vente reussie (2 TV)
    agent1->suivreCommande(101);
    agent1->vendre(stockMagasin, 102, 5); // Vente refusee (stock = 3 < 5)

    cout << "Total ventes de " << agent1->getPrenom() << " : " << agent1->getTotalVentes() << " DH" << endl;
    cout << "Commission (" << agent1->getTauxCommission() << "%) : "
         << agent1->calculerCommissionTotale() << " DH" << endl;

    // 7. Operations par le Responsable de Magasin (Stock + Ventes)
    cout << "\n=== Operations par le Responsable de Magasin ===" << endl;
    resp->ajouterProduit(Produit(104, "Smartphone Galaxy", 3500.0, 8));
    resp->vendre(stockMagasin, 103, 4); // Vente de 4 cafetieres
    resp->supprimerProduit(102);        // Suppression de la machine a laver
    resp->verifierStock();

    // Liberation de la memoire (destructeur virtuel appele)
    delete admin;
    delete agent1;
    delete agent2;
    delete resp;

    return 0;
}