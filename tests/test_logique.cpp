#include "../regles/include/Partie.h"
#include <NKLogger/NkLog.h>

static nk_uint32 gTestsPasses = 0;
static nk_uint32 gTestsEchoues = 0;

#define VERIFIER(cond, msg)                                            \
    do {                                                               \
        if (cond) {                                                    \
            gTestsPasses++;                                            \
        } else {                                                       \
            gTestsEchoues++;                                           \
            logger.Error("[ECHEC] {0} (ligne {1})", msg, __LINE__);    \
        }                                                              \
    } while (0)

// 1. Scénario de base sur 10 pas
static void TestScenario10Pas()
{
    logger.Info("=== Test 1 : Scenario 10 pas ===");
    Partie p;

    nk_uint32 c1 = p.CreerCommande(101, 2, 20);
    VERIFIER(c1 == 1, "Creation commande ID 1");
    VERIFIER(p.PreparerPlat(c1), "Preparation plat");
    VERIFIER(p.ChargerPlat(c1), "Chargement plat");

    for (nk_uint32 i = 0; i < 10; ++i)
    {
        p.AvancerLivreur(20);
        p.AvancerPas();
    }

    VERIFIER(p.ObtenirPasActuel() == 10, "Pas actuel doit etre 10");
    VERIFIER(p.ObtenirLivreurPosition() == 200, "Position livreur doit etre 200 cm");

    VERIFIER(p.Livrer(c1), "Livraison commande 1");
    Commande* cmd = p.ObtenirCommande(c1);
    VERIFIER(cmd != nullptr && cmd->ObtenirEtat() == EtatCommande::Livree, "Etat commande Livree");
    VERIFIER(cmd->ObtenirNote() == 3, "Note attendue = 3 pour usure 40");
    VERIFIER(p.ObtenirScore() == kScoreLivraison + kBonusIntact, "Score = 1200 MboaCfa");
    VERIFIER(p.ObtenirClientsServis() == 1, "1 client servi");
    VERIFIER(p.ObtenirEtatPartie() == EtatPartie::EnCours, "Partie toujours en cours");
}

// 2. Événements ville (Pluie, Marché, RouteCoupée) et Signal Danger
static void TestEvenementsEtSignaux()
{
    logger.Info("=== Test 2 : Evenements ville et signaux ===");
    Partie p;

    nk_uint32 c1 = p.CreerCommande(101, 2, 50);
    p.PreparerPlat(c1);
    p.ChargerPlat(c1);

    p.CreerEvenement(TypeEvenement::Pluie, 1, 5, 0);
    p.CreerEvenement(TypeEvenement::Marche, 1, 5, 0);
    p.AvancerPas();

    VERIFIER(p.EstPluieActive(), "Pluie active au pas 1");
    VERIFIER(p.EstMarcheActif(), "Marche actif au pas 1");
    
    p.AvancerLivreur(20);
    VERIFIER(p.ObtenirLivreurPosition() == 10, "Vitesse reduite de moitie par le marche");
    Plat* plat = p.ObtenirPlat(p.ObtenirCommande(c1)->ObtenirPlatId());
    VERIFIER(plat != nullptr && plat->ObtenirUsure() == 4, "Usure = 4 avec pluie + marche");

    p.CreerEvenement(TypeEvenement::RouteCoupee, 1, 10, 1);
    VERIFIER(!p.ObtenirVille().EstOuverte(1), "Route 1 coupee");
    p.AvancerLivreur(20);
    VERIFIER(p.ObtenirLivreurPosition() == 10, "Livreur bloque sur route coupee");

    nk_uint32 sigId = p.EnvoyerSignal(TypeSignal::Danger, c1);
    VERIFIER(p.AppliquerSignal(sigId), "Application signal Danger");
    VERIFIER(p.ObtenirSignal(sigId)->EstLu(), "Signal marque lu");
    VERIFIER(p.ObtenirLivreurRoute() == 3, "Livreur devie sur la route 3");
    VERIFIER(p.ObtenirLivreurPosition() == 0, "Position reinitialisee sur nouvelle route");
}

// 3. Condition de victoire (5 clients livrés à temps)
static void TestVictoire()
{
    logger.Info("=== Test 3 : Victoire (5 clients) ===");
    Partie p;

    for (nk_uint32 i = 1; i <= 5; ++i)
    {
        nk_uint32 cid = p.CreerCommande(i, 2, 100);
        p.PreparerPlat(cid);
        p.ChargerPlat(cid);
        p.AvancerLivreur(10);
        p.AvancerPas();
        p.Livrer(cid);
    }

    VERIFIER(p.ObtenirClientsServis() == 5, "5 clients servis");
    VERIFIER(p.ObtenirPlatsAbimes() == 0, "0 plat abime");
    VERIFIER(p.ObtenirScore() == 5 * (kScoreLivraison + kBonusIntact), "Score = 6000 MboaCfa");
    VERIFIER(p.ObtenirEtatPartie() == EtatPartie::Gagnee, "EtatPartie == Gagnee");
}

// 4. Condition de défaite (délai dépassé)
static void TestDefaiteDelai()
{
    logger.Info("=== Test 4 : Defaite (delai depasse) ===");
    Partie p;

    nk_uint32 c1 = p.CreerCommande(1, 2, 3);
    for (nk_uint32 i = 0; i < 4; ++i)
    {
        p.AvancerPas();
    }

    VERIFIER(p.ObtenirCommande(c1)->ObtenirEtat() == EtatCommande::Ratee, "Commande marquee Ratee");
    VERIFIER(p.ObtenirClientsRates() == 1, "1 client rate");
    VERIFIER(p.ObtenirEtatPartie() == EtatPartie::Perdue, "EtatPartie == Perdue");
}

// Scénario commun pour le test double
static void ExecuterScenarioIdentique(Partie& p)
{
    nk_uint32 c1 = p.CreerCommande(10, 2, 40);
    nk_uint32 c2 = p.CreerCommande(20, 3, 60);
    p.CreerEvenement(TypeEvenement::Pluie, 2, 8, 0);
    p.CreerEvenement(TypeEvenement::Marche, 5, 12, 0);

    p.PreparerPlat(c1);
    p.ChargerPlat(c1);
    for (nk_uint32 i = 0; i < 6; ++i)
    {
        p.AvancerLivreur(25);
        p.AvancerPas();
    }
    p.Livrer(c1);

    p.PreparerPlat(c2);
    p.ChargerPlat(c2);
    nk_uint32 sig = p.EnvoyerSignal(TypeSignal::Direction,c2);
    p.AppliquerSignal(sig);
    for (nk_uint32 i = 0; i < 6; ++i)
    {
        p.AvancerLivreur(30);
        p.AvancerPas();
    }
    p.Livrer(c2);
}

// 5. Deux copies du scénario nourries par des mêmes entrées finissent dans le même état
static void TestDoubleCopie()
{
    logger.Info("=== Test 5 : Double copie ===");
    Partie p1;
    Partie p2;

    ExecuterScenarioIdentique(p1);
    ExecuterScenarioIdentique(p2);

    VERIFIER(p1.ObtenirPasActuel() == p2.ObtenirPasActuel(), "Memes pas actuels");
    VERIFIER(p1.ObtenirScore() == p2.ObtenirScore(), "Memes scores");
    VERIFIER(p1.ObtenirClientsServis() == p2.ObtenirClientsServis(), "Memes clients servis");
    VERIFIER(p1.ObtenirClientsRates() == p2.ObtenirClientsRates(), "Memes clients rates");
    VERIFIER(p1.ObtenirPlatsAbimes() == p2.ObtenirPlatsAbimes(), "Memes plats abimes");
    VERIFIER(p1.ObtenirEtatPartie() == p2.ObtenirEtatPartie(), "Memes etats de partie");
    VERIFIER(p1.ObtenirLivreurRoute() == p2.ObtenirLivreurRoute(), "Memes routes livreur");
    VERIFIER(p1.ObtenirLivreurPosition() == p2.ObtenirLivreurPosition(), "Memes position livreur");
}

int main()
{
    TestScenario10Pas();
    TestEvenementsEtSignaux();
    TestVictoire();
    TestDefaiteDelai();
    TestDoubleCopie();

    logger.Info("=============================================");
    logger.Info("*** RESULTAT : {0} passes, {1} echoues ***", gTestsPasses, gTestsEchoues);
    logger.Info("=============================================");
    return (gTestsEchoues == 0) ? 0 : 1;
}
