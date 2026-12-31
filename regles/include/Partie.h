#pragma once

#include "Types.h"
#include "Ville.h"
#include "Commande.h"
#include "Plat.h"
#include "Signal.h"
#include "EvenementVille.h"
#include <NKContainers/Sequential/NkVector.h>

struct Livreur
{
    nk_uint32 mRouteId = 1;
    nk_uint32 mPosition = 0; // en cm
    nk_uint32 mVitesse = 0;  // cm/pas
    nk_uint32 mPlatId = 0;   // 0
};

class Partie
{
public:
    Partie();

    nk_uint32 CreerCommande(nk_uint32 clientId, nk_uint32 adresse, nk_uint32 delaiPas);
    bool PreparerPlat(nk_uint32 commandeId);
    bool ChargerPlat(nk_uint32 commandeId);
    void AvancerLivreur(nk_uint32 vitesse);
    nk_uint32 EnvoyerSignal(TypeSignal type, nk_uint32 commandeId);
    bool AppliquerSignal(nk_uint32 signalId);
    bool Livrer(nk_uint32 commandeId);
    nk_uint32 CreerEvenement(TypeEvenement type, nk_uint32 pasDebut, nk_uint32 pasFin, nk_uint32 routeId);
    void AvancerPas();

    nk_uint32 ObtenirPasActuel() const { return mPasActuel; }
    nk_int32 ObtenirScore() const { return mScore; }
    nk_uint32 ObtenirClientsServis() const { return mClientsServis; }
    nk_uint32 ObtenirClientsRates() const { return mClientsRates; }
    nk_uint32 ObtenirPlatsAbimes() const { return mPlatsAbimes; }
    EtatPartie ObtenirEtatPartie() const { return mEtatPartie; }
    nk_uint32 ObtenirLivreurRoute() const { return mLivreur.mRouteId; }
    nk_uint32 ObtenirLivreurPosition() const { return mLivreur.mPosition; }
    Ville& ObtenirVille() { return mVille; }
    const Ville& ObtenirVille() const { return mVille; }
    Commande* ObtenirCommande(nk_uint32 id);
    Plat* ObtenirPlat(nk_uint32 id);
    Signal* ObtenirSignal(nk_uint32 id);
    bool EstPluieActive() const;
    bool EstMarcheActif() const;

private:
    nk_uint32 CalculerNote(nk_uint32 usure, bool abime) const;
    void VerifierFinPartie();

    nk_uint32 mPasActuel = 0;
    nk_int32 mScore = 0;
    nk_uint32 mClientsServis = 0;
    nk_uint32 mClientsRates = 0;
    nk_uint32 mPlatsAbimes = 0;
    EtatPartie mEtatPartie = EtatPartie::EnCours;

    Ville mVille;
    NkVector<Commande> mCommandes;
    NkVector<Plat> mPlats;
    NkVector<Signal> mSignaux;
    NkVector<EvenementVille> mEvenements;
    Livreur mLivreur;

    nk_uint32 mProchainCommandeId = 1;
    nk_uint32 mProchainPlatId = 1;
    nk_uint32 mProchainSignalId = 1;
    nk_uint32 mProchainEvenementId = 1;
};
