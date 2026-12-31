#pragma once

#include "Types.h"

class Plat
{
public:
    Plat(nk_uint32 id, nk_uint32 commandeId);
    nk_uint32 ObtenirId() const { return mId; }
    nk_uint32 ObtenirCommandeId() const { return mCommandeId; }
    EtatPlat ObtenirEtat() const { return mEtat; }
    nk_uint32 ObtenirUsure() const { return mUsure; }
    bool EstAbime() const { return mEtat == EtatPlat::Abime; }
    void AjouterUsure(nk_uint32 qte);
    void MarquerCharge() { mEtat = EtatPlat::Charge; }
    void MarquerLivre() { if (mEtat != EtatPlat::Abime) mEtat = EtatPlat::Livre; }

private:
    nk_uint32 mId;
    nk_uint32 mCommandeId;
    EtatPlat mEtat = EtatPlat::Prepare;
    nk_uint32 mUsure = 0;
};
