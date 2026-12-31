#pragma once

#include "Types.h"

class Commande
{
public:
    Commande(nk_uint32 id, nk_uint32 clientId, nk_uint32 adresse, nk_uint32 delaiPas);
    nk_uint32 ObtenirId() const { return mId; }
    nk_uint32 ObtenirClientId() const { return mClientId; }
    nk_uint32 ObtenirAdresse() const { return mAdresse; }
    nk_uint32 ObtenirPlatId() const { return mPlatId; }
    EtatCommande ObtenirEtat() const { return mEtat; }
    nk_uint32 ObtenirDelaiPas() const { return mDelaiPas; }
    nk_uint32 ObtenirNote() const { return mNote; }
    void DefinirPlatId(nk_uint32 platId) { mPlatId = platId; }
    void MarquerPreparee() { mEtat = EtatCommande::Preparee; }
    void MarquerChargee() { mEtat = EtatCommande::Chargee; }
    void MarquerLivree(nk_uint32 note) { mEtat = EtatCommande::Livree; mNote = note; }
    void MarquerRatee() { mEtat = EtatCommande::Ratee; }

private:
    nk_uint32 mId;
    nk_uint32 mClientId;
    nk_uint32 mAdresse;
    nk_uint32 mPlatId = 0;
    EtatCommande mEtat = EtatCommande::Recue;
    nk_uint32 mDelaiPas;
    nk_uint32 mNote = 0;
};
