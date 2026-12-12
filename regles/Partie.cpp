#include "Partie.h"

Partie::Partie()
{
    // Ville fixe
    mVille.AjouterRoute(1, 2, 2);
    mVille.AjouterRoute(2, 3, 4);
    mVille.AjouterRoute(1, 3, 3);
    mLivreur.mRouteId = 1;
}

nk_uint32 Partie::CreerCommande(nk_uint32 clientId, nk_uint32 adresse, nk_uint32 delaiPas)
{
    nk_uint32 id = mProchainCommandeId++;
    Commande c(id, clientId, adresse, delaiPas);
    mCommandes.PushBack(c);
    return id;
}

bool Partie::PreparerPlat(nk_uint32 commandeId)
{
    Commande* cmd = ObtenirCommande(commandeId);
    if (cmd == nullptr || cmd->ObtenirEtat() != EtatCommande::Recue)
        return false;
    nk_uint32 platId = mProchainPlatId++;
    Plat p(platId, commandeId);
    mPlats.PushBack(p);
    cmd->DefinirPlatId(platId);
    cmd->MarquerPreparee();
    return true;
}

bool Partie::ChargerPlat(nk_uint32 commandeId)
{
    Commande* cmd = ObtenirCommande(commandeId);
    if (cmd == nullptr || cmd->ObtenirEtat() != EtatCommande::Preparee)
        return false;
    Plat* plat = ObtenirPlat(cmd->ObtenirPlatId());
    if (plat == nullptr)
        return false;
    cmd->MarquerChargee();
    plat->MarquerCharge();
    mLivreur.mPlatId = plat->ObtenirId();
    return true;
}

void Partie::AvancerLivreur(nk_uint32 vitesse)
{
    if (mEtatPartie != EtatPartie::EnCours)
        return;
    const Route* route = mVille.ObtenirRoute(mLivreur.mRouteId);
    if (route == nullptr || !route->EstOuverte())
    {
        mLivreur.mVitesse = 0;
        return;
    }
    nk_uint32 vitesseEffective = vitesse;
    if (EstMarcheActif())
        vitesseEffective = vitesse / 2;
    mLivreur.mVitesse = vitesseEffective;
    mLivreur.mPosition += vitesseEffective;
    if (mLivreur.mPlatId != 0)
    {
        Plat* plat = ObtenirPlat(mLivreur.mPlatId);
        if (plat != nullptr)
        {
            bool etaitAbime = plat->EstAbime();
            nk_uint32 qte = (vitesseEffective * route->ObtenirDifficulte()) / 10;
            if (EstPluieActive())
                qte += 2;
            plat->AjouterUsure(qte);
            if (plat->EstAbime() && !etaitAbime)
                mPlatsAbimes++;
        }
    }
}

nk_uint32 Partie::EnvoyerSignal(TypeSignal type, nk_uint32 commandeId)
{
    nk_uint32 id = mProchainSignalId++;
    Signal s(id, type, commandeId, mPasActuel);
    mSignaux.PushBack(s);
    return id;
}

bool Partie::AppliquerSignal(nk_uint32 signalId)
{
    Signal* sig = ObtenirSignal(signalId);
    if (sig == nullptr || sig->EstLu())
        return false;
    sig->MarquerLu();
    if (sig->ObtenirType() == TypeSignal::Danger)
    {
        const Route* route = mVille.ObtenirRoute(mLivreur.mRouteId);
        if (route != nullptr && !route->EstOuverte())
        {
            mLivreur.mRouteId = 3;
            mLivreur.mPosition = 0;
        }
    }
    return true;
}

bool Partie::Livrer(nk_uint32 commandeId)
{
    Commande* cmd = ObtenirCommande(commandeId);
    if (cmd == nullptr || cmd->ObtenirEtat() != EtatCommande::Chargee)
        return false;
    Plat* plat = ObtenirPlat(cmd->ObtenirPlatId());
    if (plat == nullptr)
        return false;
    bool abime = plat->EstAbime();
    nk_uint32 note = CalculerNote(plat->ObtenirUsure(), abime);
    cmd->MarquerLivree(note);
    plat->MarquerLivre();
    mScore += kScoreLivraison;
    if (abime)
        mScore -= kMalusAbime;
    else
        mScore += kBonusIntact;
    mClientsServis++;
    mLivreur.mPlatId = 0;
    VerifierFinPartie();
    return true;
}

nk_uint32 Partie::CreerEvenement(TypeEvenement type, nk_uint32 pasDebut, nk_uint32 pasFin, nk_uint32 routeId)
{
    nk_uint32 id = mProchainEvenementId++;
    EvenementVille e(id, type, pasDebut, pasFin, routeId);
    mEvenements.PushBack(e);
    if (type == TypeEvenement::RouteCoupee && routeId != 0)
        mVille.CouperRoute(routeId);
    return id;
}

void Partie::AvancerPas()
{
    if (mEtatPartie != EtatPartie::EnCours)
        return;
    mPasActuel++;
    for (nk_uint32 i = 0; i < mCommandes.Size(); ++i)
    {
        Commande& cmd = mCommandes[i];
        EtatCommande etat = cmd.ObtenirEtat();
        if ((etat == EtatCommande::Recue || etat == EtatCommande::Preparee || etat == EtatCommande::Chargee)
            && mPasActuel > cmd.ObtenirDelaiPas())
        {
            cmd.MarquerRatee();
            mClientsRates++;
        }
    }
    VerifierFinPartie();
}

Commande* Partie::ObtenirCommande(nk_uint32 id)
{
    for (nk_uint32 i = 0; i < mCommandes.Size(); ++i)
    {
        if (mCommandes[i].ObtenirId() == id)
            return &mCommandes[i];
    }
    return nullptr;
}

Plat* Partie::ObtenirPlat(nk_uint32 id)
{
    for (nk_uint32 i = 0; i < mPlats.Size(); ++i)
    {
        if (mPlats[i].ObtenirId() == id)
            return &mPlats[i];
    }
    return nullptr;
}

Signal* Partie::ObtenirSignal(nk_uint32 id)
{
    for (nk_uint32 i = 0; i < mSignaux.Size(); ++i)
    {
        if (mSignaux[i].ObtenirId() == id)
            return &mSignaux[i];
    }
    return nullptr;
}

bool Partie::EstPluieActive() const
{
    for (nk_uint32 i = 0; i < mEvenements.Size(); ++i)
    {
        if (mEvenements[i].ObtenirType() == TypeEvenement::Pluie && mEvenements[i].EstActif(mPasActuel))
            return true;
    }
    return false;
}

bool Partie::EstMarcheActif() const
{
    for (nk_uint32 i = 0; i < mEvenements.Size(); ++i)
    {
        if (mEvenements[i].ObtenirType() == TypeEvenement::Marche && mEvenements[i].EstActif(mPasActuel))
            return true;
    }
    return false;
}

nk_uint32 Partie::CalculerNote(nk_uint32 usure, bool abime) const
{
    if (abime)
        return 2;
    if (usure < 20)
        return 5;
    if (usure < 40)
        return 4;
    return 3;
}

void Partie::VerifierFinPartie()
{
    if (mEtatPartie != EtatPartie::EnCours)
        return;
    if (mClientsRates >= 1 || mPlatsAbimes >= 2)
    {
        mEtatPartie = EtatPartie::Perdue;
        return;
    }
    if (mClientsServis == 5 && mPlatsAbimes <= 1)
    {
        mEtatPartie = EtatPartie::Gagnee;
        return;
    }
    if (mPasActuel >= kDureeJournee)
    {
        if (mClientsServis == 5 && mPlatsAbimes <= 1)
            mEtatPartie = EtatPartie::Gagnee;
        else
            mEtatPartie = EtatPartie::Perdue;
    }
}
