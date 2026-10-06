# HTBX_01Ressources
Hitbox documentation and file ressources

## CATIA : ouverture de `02_MakingRessources/_CAO/HITBOX.CATProduct`

**Problème** : chargement puis plantage. CATIA V5R21 installé en 32 bits (`B21\intel_a`), limité à ~4 Go de RAM quelle que soit la machine. L'assemblage charge des pièces très lourdes : `SYSTEM/LedStrips_Smooth` (190 Mo), `Hitbox_WorkFile_main` (175 Mo), `SYSTEM/LedStrips_WorkFile` (59 Mo), visserie `_standard/*` (~27 Mo chacune). Désactiver un composant dans l'arbre n'empêche **pas** son chargement en mémoire.

**Solution** : Outils > Options > Général > Document > décocher « Charger les documents référencés », puis ouvrir le produit (arbre seul, sans géométrie) et charger à la main les composants utiles (clic droit > Composants > Charger) en évitant les gros fichiers ci-dessus. Fichier > Bureau permet de voir les liens sans rien charger. Recocher l'option ensuite si besoin. Long terme : CATIA 64 bits ou alléger ces pièces.
