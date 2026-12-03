#include "carte_campus.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};

        std::cout << "Numero : " << carte.numero() << '\n';
        std::cout << "Matricule : " << carte.matricule() << '\n';

        carte.recharger(5000);
        std::cout << "Recharge de 5000 F effectuee.\n";

        if (carte.payer(1500, "Cafeteria")) {
            std::cout << "Paiement de 1500 F accepte.\n";
        }

        if (!carte.payer(4000, "Reprographie")) {
            std::cout << "Paiement de 4000 F refuse : solde insuffisant ("
                      << carte.solde() << " F)\n";
        }

        std::cout << "\nHistorique :\n";

        for (const auto& operation : carte.historique()) {
            if (operation.type == TypeOperation::Recharge) {
                std::cout << "Recharge : +";
            } else {
                std::cout << "Paiement : -";
            }

            std::cout << operation.montant << " F"
                      << " | " << operation.libelle
                      << " | Solde apres : "
                      << operation.soldeApres << " F\n";
        }

        carte.bloquer();
        std::cout << "\nCarte bloquee.\n";

        try {
            carte.recharger(1000);
        } catch (const std::logic_error& e) {
            std::cout << "Operation refusee : " << e.what() << '\n';
        }

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }

    return 0;
}
