#pragma once

#include "Types.h"

class Signal
{
public:
    Signal(nk_uint32 id, TypeSignal type, nk_uint32 commandeId, nk_uint32 pasEmission);
    nk_uint32 ObtenirId() const { return mId; }
    TypeSignal ObtenirType() const { return mType; }
    nk_uint32 ObtenirCommandeId() const { return mCommandeId; }
    nk_uint32 ObtenirPasEmission() const { return mPasEmission; }
    bool EstLu() const { return mLu; }
    void MarquerLu() { mLu = true; }

private:
    nk_uint32 mId;
    TypeSignal mType;
    nk_uint32 mCommandeId;
    nk_uint32 mPasEmission;
    bool mLu = false;
};
