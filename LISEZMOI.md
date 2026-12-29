# Carthage Airways · Module 6 « Gestion des aéroports » (Ela)

Un seul `aeroport.c`, un seul `aeroport.h`, un `main.c`. Les fonctions sur `aeroports.txt` sont celles du projet d'origine.

## Compiler et lancer

```sh
make -f Makefile.simple          # ou : chmod +x autogen.sh && ./autogen.sh && make
make -f Makefile.simple test-aeroport  # tests de régression CRUD et lecture
./src/carthage                   # TOUJOURS depuis ce dossier (les .txt y sont)
```

| Identifiant | Mot de passe | Espace |
|---|---|---|
| `admin` | `admin123` | administrateur |
| `07418529` | `rania` | passager |

## Cahier des charges → fonctions de `aeroport.c`

| Demande | Fonctions |
|---|---|
| Ajouter, modifier, supprimer, unicité, contrôles | `ajouter_aeroport`, `modifier_aeroport`, `supprimer_aeroport` |
| Rechercher et filtrer | `filtrer_aeroports` |
| Recherche du passager par ville ou code IATA | `ae_espace_rechercher`, `ae_espace_details` |
| Affecter les aéroports à un vol (fonction spécifique) | `affecter_aeroports`, `verifierAffectation` |
| Option 1 : statistiques et vols par période | `statistiques_aeroport`, `compter_vols_periode` |
| Option 2 : charge du jour | `compter_vols_jour`, `verifier_capacite` |

Combos **statiques** : `ae_combo_statut`, `ae_combo_f_type`, `ae_combo_periode`. Combos **dynamiques** : `ae_combo_f_pays`, `ae_combo_aff_dep`, `ae_combo_aff_arr`.

## Ajouté par rapport au projet d'origine

- Écrans « Affecter à un vol », « Statistiques », « Charge du jour » et recherche du passager.
- Statut (Ouvert, Fermé, En travaux) enregistré dans `aeroports.txt` ; une ancienne ligne sans statut est lue « Ouvert ».
- Code IATA mis en majuscules ; un fichier `.tmp` oublié ne bloque plus l'enregistrement.
- Vols lus dans le `vols.txt` commun.
- `GUIDE_ORAL.md`, le rapport de tests et le dossier `tests/` d'origine ne sont pas repris : ils décrivent l'ancien code.

## Choix à valider en équipe

- Un aéroport qui a encore des vols à venir ne peut pas être supprimé.
- Deux aéroports de la même ville (CDG et ORY) ne peuvent pas être le départ et l'arrivée d'un même vol.
- Affecter des aéroports change aussi les villes du vol.
- Un vol sans code IATA compte pour le premier aéroport enregistré dans sa ville.

## Format commun de vols.txt

```
id;depart;arrivee;date_dep;date_arr;prix;escales;numero;passagers;avion;iata_dep;iata_arr
2001;Tunis;Paris;2026-11-15 08:00;2026-11-15 11:00;450.00;0;TU101;90;TS-IOL;TUN;CDG
```

Les 7 premiers champs sont ceux du module 3 (Réservations). `-` veut dire « pas encore choisi ».
Les autres modules gardent l'`id` ; le numéro (TU101) est seulement affiché.

## À la fusion

| Fichier | Que faire |
|---|---|
| `src/aeroport.c`, `src/aeroport.h` | copier tels quels dans `src/` du projet commun |
| `src/callbacks.c` | copier seulement la partie « MODULE », à la fin du `callbacks.c` commun |
| `carthage.glade` | reprendre `ae_vbox_module` (page Aéroports de l'admin), `ae_hbox_epage` et l'entrée de menu `esp_nav_ae` (espace passager) |
| `main.c`, `connexion.c/.h`, `ui_*`, `support.*` | ne pas copier : déjà dans le projet commun |
| `Makefile` | ajouter `aeroport.o` ; si les `.txt` sont ailleurs : `-DFICHIER_VOLS='"data/vols.txt"'` |

Appels à ajouter dans le projet commun, après `ui_habiller()` et `shell_attacher()` :

```c
ae_admin_ouvrir(fenetre_admin);
ae_espace_ouvrir(fenetre_passager);          /* shell_attacher : ajouter le code "ae" */
```
