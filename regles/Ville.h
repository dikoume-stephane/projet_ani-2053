#pragma once

#include "Types.h"
#include <NKContainers/Sequential/NkVector.h>


class Route
{
    
    public:
        Route(nk_uint32 id, nk_uint32 debut, nk_uint32 fin, nk_uint32 difficulte);
        nk_uint32 ObtenirId() const { return mId; }
        nk_uint32 ObtenirDebut() const { return mDebut; }
        nk_uint32 ObtenirFin() const { return mFin; }
        StatutRoute ObtenirStatut() const { return mStatut; }
        nk_uint32 ObtenirDifficulte() const { return mDifficulte; }
        void Couper() { mStatut = StatutRoute::Coupee; }
        void Ouvrir() { mStatut = StatutRoute::Ouverte; }
        bool EstOuverte() const { return mStatut == StatutRoute::Ouverte; }

    private:
        nk_uint32 mId;
        nk_uint32 mDebut;
        nk_uint32 mFin;
        StatutRoute mStatut;
        nk_uint32 mDifficulte;
};

class Ville
{
    public:
        Ville() = default;
        void AjouterRoute(nk_uint32 debut, nk_uint32 fin, nk_uint32 difficulte);
        Route* ObtenirRoute(nk_uint32 id);
        const Route* ObtenirRoute(nk_uint32 id) const;
        void CouperRoute(nk_uint32 id);
        void OuvrirRoute(nk_uint32 id);
        bool EstOuverte(nk_uint32 id) const;
        nk_uint32 ObtenirNombreRoutes() const { return mRoutes.Size(); }

    private:
        NkVector<Route> mRoutes;
        nk_uint32 mProchainId = 1;
};
