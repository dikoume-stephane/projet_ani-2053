#pragma once

#include "regles/Partie.h"
#include <NKCanvas/App/NkCanvasGuiApp.h>
#include <NKImage/Core/NkImage.h>
#include <NKEvent/NkKeyboardEvent.h>

namespace nkentseu::mboaveroo
{
    // Application NKCanvasGuiApp. L'interface est une projection de Partie :
    // aucune valeur de score, de route ou d'état de commande n'est simulée ici.
    class Ecran final : public renderer::NkCanvasGuiApp
    {
    public:
        Ecran();

    protected:
        bool OnGuiInit() override;
        void OnTick(float32 deltaTime) override;
        void OnDraw(nkgui::NkGuiDrawList& dl) override;
        bool OnPointer(const NkPointer& pointer) override;
        bool OnKeyPress(const NkKeyPressEvent& event) override;
        bool OnEvent(const NkEvent& event) override;

    private:
        static constexpr float32 kPasSecondes = 1.0f / 60.0f;
        static constexpr uint32 kNombreCommandes = 5;
        static constexpr uint32 kTexPlan = 0x4D420102u;
        static constexpr uint32 kTexAnimation = 0x4D420103u;

        void AvancerPasFixes();
        void TraiterClic(float32 x, float32 y);
        void PreparerSelection();
        void ChargerSelection();
        void LivrerSelection();
        void AppliquerDernierSignal();
        bool ChargerImage(const char* chemin, NkImage& image, uint32 texId);
        void DessinerBarreHaut(nkgui::NkGuiDrawList& dl, float32 sx, float32 sy);
        void DessinerVueLivreur(nkgui::NkGuiDrawList& dl, float32 sx, float32 sy);
        void DessinerVueBoutique(nkgui::NkGuiDrawList& dl, float32 sx, float32 sy);
        void DessinerCommandesEtActions(nkgui::NkGuiDrawList& dl, float32 sx, float32 sy);
        void DessinerLivreurProcedural(nkgui::NkGuiDrawList& dl, float32 sx, float32 sy);
        void Texte(nkgui::NkGuiDrawList& dl, float32 x, float32 y, const char* contenu,
                   const nkgui::NkColor& couleur, float32 largeur = -1.0f);
        void TexteBoite(nkgui::NkGuiDrawList& dl, const nkgui::NkRect& boite,
                        const char* contenu, const nkgui::NkColor& couleur);
        nkgui::NkRect R(float32 x, float32 y, float32 w, float32 h, float32 sx, float32 sy) const;
        nkgui::NkColor Couleur(uint8 r, uint8 g, uint8 b, uint8 a = 255) const;

        Partie mPartie;
        NkImage mImagePlan;
        NkImage mPlancheAnimation;
        bool mImagePlanPrete = false;
        bool mPlancheAnimationPrete = false;
        bool mRoute2Coupee = false;
        bool mToucheAccelerer = false;
        bool mToucheFreiner = false;
        float32 mAccumulateur = 0.0f;
        float32 mTempsJeu = 0.0f;
        uint32 mCommandeSelectionnee = 1;
        uint32 mDernierSignalId = 0;
        TypeSignal mTypeSignalSelectionne = TypeSignal::Danger;
        const char* mDernierMessage = "Prêt : sélectionne une commande.";
    };
}
