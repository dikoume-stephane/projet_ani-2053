# Les règles de mboaveroo

## 1 L'idée
La boutique reçoit des commandes, prépare les plats. Le livreur les conduit sur les routes abimées. La boutique voit le plan (routes coupées, bouchons) et envoie des signaux (direction, danger, changement d'adresse). La ville vit la même vie des deux côtés (pluie, route coupée). Les plats s'abîment selon la conduite. Les clients notent la livraison à l'arrivé. **Victoire :** tous les clients servis à temps. **Défaite :** un client non servi à temps, ou trop de plats abîmés.

## 2 Chiffres
pour démarrer :
- **Journée = 5 commandes**, durée **300 pas** de logique.
- **1 pas = 1/60 s de jeu**.
- **Victoire :** les 5 clients sont livrés avant leur délai, avec au plus 1 plats abîmé.
- **Défaite :** un délai dépassé, ou 2 plats abîmés, ou fin des 300 pas avec des clients non servis.
- **Score :** +1000 MboaCfa par livraison à temps, +200 MboaCfa bonus si plats intact, −200 MboaCfa par plats abîmé, note du client de 1 à 5 etoiles (selon le délai et l'usure).


## 3 Les objets


**Commande**
- atributs : `id`, `clientId`, `adresse`, `platId`, `etat` (Reçue / Préparée / Chargée / Livrée / Ratée), `delaiPas` (pas limite), `note` .
- Créée : quand la boutique reçoit la commande. Détruite : à la fin de la journée (ou quand elle est livrée/ratée et archivée).

**plats**
- atributs : `id`, `commandeId`, `etat` (Préparé / Chargé / Livré / Abîmé), `usure` (0 = intact, 100 = détruit).
- Créé : à la préparation. Détruit : à la livraison (ou à la fin).
- Règle d'usure : l'usure augmente quand le livreur roule vite sur route abimée ou sous la pluie. Si `usure >= 70`, le plat est Abimé.

**signaux** (envoyé par la boutique au livreur)
- atributs : `id`, `type` (Direction / Danger(route abimé) / ChangementAdresse), `commandeId`, `lu` (oui/non).
- Créé : quand la boutique envoie un signal. Détruit : quand le livreur l'a lu et appliqué (ou après 30 pas).

**Événement** (pour que la ville vive la même vie des deux côtés)
- atributs : `id`, `type` (Pluie / Marché / RouteCoupée), `pasDebut`, `pasFin`, `routeId` concernée.
- Créé : selon le scénario. Détruit : à `pasFin`.
- Effets : Pluie entrainne une routes plus glissantes (donc plus d'usure) ; Marché entrainne des bouchons (donc moin de vitesse) ; RouteCoupée entrainne une route interdite (donc on doit chercher un nouvel itineraire).

**objets globaux**
- **Ville** : liste de routes (chaque route a un `id`, `debut`, `fin`, `etat`, `statut` (Ouverte / Coupée), `difficulte`). Le livreur se déplace dessus.
- **Partie** : `pasActuel`, `score`, `clientsServis`, `clientsRates`, `platAbimes`, `etatPartie` (EnCours / Gagnée / Perdue).

## 4 Les actions (ce que les joueurs font)
En S1 les actions sont des fonctions appelées par le test.
- `PreparerPlat(commandeId)`.
- `ChargerPlat(commandeId)`:le livreur charge (Préparée → Chargée).
- `AvancerLivreur(vitesse)`: le livreur avance sur sa route (position +, usure + selon route/pluie).
- `EnvoyerSignal(type, commandeId)` : la boutique envoie un repère (crée le Repère).
- `AppliquerSignal(signalId)` : le livreur lit et applique (marque lu, change de direction ou évite la route).


## 4 Le pas de temps fixe

**Principe :** la logique n'utilise **jamais** l'horloge système (`time`, `chrono`, `NKTime`) dans `regles/`. Elle avance par **pas numérotés** : `pasActuel = 0, 1, 2, …`. À chaque pas, on applique les entrées de ce pas, puis on met à jour (délais, usure, événements). 
