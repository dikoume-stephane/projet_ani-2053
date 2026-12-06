#include "Ville.h"

Route::Route(nk_uint32 id, nk_uint32 debut, nk_uint32 fin, nk_uint32 difficulte)
    : mId(id), mDebut(debut), mFin(fin), mStatut(StatutRoute::Ouverte), mDifficulte(difficulte)
{
}

void Ville::AjouterRoute(nk_uint32 debut, nk_uint32 fin, nk_uint32 difficulte)
{
    Route r(mProchainId++, debut, fin, difficulte);
    mRoutes.PushBack(r);
}

Route* Ville::ObtenirRoute(nk_uint32 id)
{
    for (nk_uint32 i = 0; i < mRoutes.Size(); ++i)
    {
        if (mRoutes[i].ObtenirId() == id)
            return &mRoutes[i];
    }
    return nullptr;
}

const Route* Ville::ObtenirRoute(nk_uint32 id) const
{
    for (nk_uint32 i = 0; i < mRoutes.Size(); ++i)
    {
        if (mRoutes[i].ObtenirId() == id)
            return &mRoutes[i];
    }
    return nullptr;
}

void Ville::CouperRoute(nk_uint32 id)
{
    Route* r = ObtenirRoute(id);
    if (r != nullptr)
        r->Couper();
}

void Ville::OuvrirRoute(nk_uint32 id)
{
    Route* r = ObtenirRoute(id);
    if (r != nullptr)
        r->Ouvrir();
}

bool Ville::EstOuverte(nk_uint32 id) const
{
    const Route* r = ObtenirRoute(id);
    return r != nullptr && r->EstOuverte();
}
