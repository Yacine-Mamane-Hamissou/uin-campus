#include "carte_campus.hpp"
#include <exception>
#include <print>
int main() {
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};
        carte.recharger(5000);
        if (!carte.payer(1500, "Cafeteria")) {
            std::println("Paiement refuse");
        }
        if (!carte.payer(4000, "Reprographie")) {
            std::println("Paiement de 4000 F refuse : solde insuffisant ^({} F^)", carte.solde());
        }
        std::println("\nHistorique de la carte {} :", carte.numero());
        for (const auto& op : carte.historique()) {
            const std::int64_t delta = (op.type == TypeOperation::Recharge) ? op.montant : -op.montant;
            std::println("{:<12} {:>+7} F  solde {:>6} F", op.libelle, delta, op.soldeApres);
        }
        carte.bloquer();
        carte.recharger(1000);
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
    }
}
