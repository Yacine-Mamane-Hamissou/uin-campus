#include "carte_campus.hpp"
#include <stdexcept>
#include <utility>
CarteCampus::CarteCampus(std::string numero, std::string matricule)
    : numero_{std::move(numero)}, matricule_{std::move(matricule)} {
    if (numero_.empty() || matricule_.empty()) {
        throw std::invalid_argument("CarteCampus: numero et matricule obligatoires");
    }
}
void CarteCampus::verifierOperationPossible(std::int64_t montant) const {
    if (montant <= 0) {
        throw std::invalid_argument("CarteCampus: montant strictement positif requis");
    }
    if (bloquee_) {
        throw std::logic_error("CarteCampus: carte bloquee");
    }
}
void CarteCampus::recharger(std::int64_t montant) {
    verifierOperationPossible(montant);
    solde_ += montant;
    historique_.push_back(Operation{TypeOperation::Recharge, montant, "Recharge", solde_});
}
bool CarteCampus::payer(std::int64_t montant, std::string_view libelle) {
    verifierOperationPossible(montant);
    if (montant > solde_) {
        return false;
    }
    solde_ -= montant;
    historique_.push_back(Operation{TypeOperation::Paiement, montant, std::string{libelle}, solde_});
    return true;
}
