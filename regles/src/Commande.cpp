#include "Commande.h"

Commande::Commande(nk_uint32 id, nk_uint32 clientId, nk_uint32 adresse, nk_uint32 delaiPas)
    : mId(id), mClientId(clientId), mAdresse(adresse), mDelaiPas(delaiPas)
{
}
