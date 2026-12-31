#include "Plat.h"

Plat::Plat(nk_uint32 id, nk_uint32 commandeId)
    : mId(id), mCommandeId(commandeId)
{
}

void Plat::AjouterUsure(nk_uint32 qte)
{
    if (mEtat == EtatPlat::Livre || mEtat == EtatPlat::Abime)
        return;
    mUsure += qte;
    if (mUsure > 100)
        mUsure = 100;
    if (mUsure >= kSeuilAbime)
        mEtat = EtatPlat::Abime;
}
