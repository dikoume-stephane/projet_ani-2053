#include "Signal.h"

Signal::Signal(nk_uint32 id, TypeSignal type, nk_uint32 commandeId, nk_uint32 pasEmission)
    : mId(id), mType(type), mCommandeId(commandeId), mPasEmission(pasEmission)
{
}
