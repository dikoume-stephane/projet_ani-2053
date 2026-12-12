#pragma once


#include <NKCore/NkTypes.h>
using namespace nkentseu;

// Constantes de la journée
inline constexpr nk_uint32 kDureeJournee = 300;   // 300 pas de logique
inline constexpr nk_uint32 kSeuilAbime = 70;      // usure >= 70, plat Abîmé
inline constexpr nk_uint32 kDureeSignal = 30;     // un signal expire après 30 pas
inline constexpr nk_int32 kScoreLivraison = 1000; // MboaCfa
inline constexpr nk_int32 kBonusIntact = 200;
inline constexpr nk_int32 kMalusAbime = 200;

enum class EtatCommande : nk_uint32 { Recue, Preparee, Chargee, Livree, Ratee };
enum class EtatPlat : nk_uint32 { Prepare, Charge, Livre, Abime };
enum class TypeSignal : nk_uint32 { Direction, Danger, ChangementAdresse };
enum class TypeEvenement : nk_uint32 { Pluie, Marche, RouteCoupee };
enum class StatutRoute : nk_uint32 { Ouverte, Coupee };
enum class EtatPartie : nk_uint32 { EnCours, Gagnee, Perdue };
