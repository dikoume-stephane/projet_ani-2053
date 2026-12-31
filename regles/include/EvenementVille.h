#pragma once

#include "Types.h"

class EvenementVille
{
public:
    EvenementVille(nk_uint32 id, TypeEvenement type, nk_uint32 pasDebut, nk_uint32 pasFin, nk_uint32 routeId);
    nk_uint32 ObtenirId() const { return mId; }
    TypeEvenement ObtenirType() const { return mType; }
    nk_uint32 ObtenirPasDebut() const { return mPasDebut; }
    nk_uint32 ObtenirPasFin() const { return mPasFin; }
    nk_uint32 ObtenirRouteId() const { return mRouteId; }
    bool EstActif(nk_uint32 pasActuel) const { return pasActuel >= mPasDebut && pasActuel < mPasFin; }

private:
    nk_uint32 mId;
    TypeEvenement mType;
    nk_uint32 mPasDebut;
    nk_uint32 mPasFin;
    nk_uint32 mRouteId;
};
