#include "EvenementVille.h"

EvenementVille::EvenementVille(nk_uint32 id, TypeEvenement type, nk_uint32 pasDebut, nk_uint32 pasFin, nk_uint32 routeId)
    : mId(id), mType(type), mPasDebut(pasDebut), mPasFin(pasFin), mRouteId(routeId)
{
}
