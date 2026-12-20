# Notes : transformer une vieille Kobo en cadre d'art génératif

**Le but :** comprendre comment fonctionnent un OS et un kernel. Le tableau est le
prétexte, utile et beau.

Kobo Aura Edition 2 (N236, V1) · i.MX6 SoloLite · 256 Mo de RAM · Linux 3.0.35

## OS ou kernel ?

**OS = kernel + init + commandes + applications.** Le kernel est la cuisine d'un
restaurant, seule à toucher aux fourneaux. Les programmes passent commande.

```
encre (le tableau)  ─┐
BusyBox (ls, sh...) ─┼─ demandent ──> kernel ── drivers ──> écran, horloge, batterie
init (processus 1)  ─┘  /dev, /sys
```

## La carte microSD

Tout le logiciel est sur la carte. La liseuse seule n'a rien à démarrer.

```
            CARTE KOBO                           CARTE ENCRE-OS
┌──────────────────────────────┐     ┌──────────────────────────────┐
│ zone cachée (24 Mo)          │     │ zone cachée                  │
│   U-Boot                     │ ──> │   copiée de la carte Kobo    │
│   config matérielle          │     │                              │
│   kernel, à 1 Mo du début    │     │   notre kernel               │
│   données de l'écran         │     │                              │
├──────────────────────────────┤     ├──────────────────────────────┤
│ 1 : système + Nickel         │     │ 1 : init + BusyBox + encre   │
│ 2 : restauration             │     │ 2 : logs et réglages         │
│ 3 : livres                   │     └──────────────────────────────┘
└──────────────────────────────┘
```

En USB, la Kobo d'origine ne montre que la partition 3 au Mac.

## Le démarrage

```
Kobo     : boot ROM → U-Boot → kernel → init → rcS → Nickel
encre-os : boot ROM → U-Boot → kernel → init → encre
```

1. La **boot ROM**, gravée dans la puce, trouve U-Boot.
2. **U-Boot** charge le kernel en RAM et lui dit où est le système : `root=`.
3. Le **kernel** ouvre cette partition et lance `/sbin/init`.
4. **`init`** prépare `/proc`, `/sys` et `/dev`, puis lance l'application.

Sans `init`, le kernel s'arrête : _No init found_. Le `rcS` de Kobo fait la même chose
que notre `init`, en plus long.

## Lexique pour dev web

| Terme                      | En bref                                          | Équivalent approximatif         |
| -------------------------- | ------------------------------------------------ | ------------------------------- |
| Kernel                     | pilote le matériel                               | ce qu'il y a derrière `fetch()` |
| Driver                     | la partie du kernel qui gère un composant        | un connecteur                   |
| Nickel                     | l'app de lecture de Kobo, pas l'OS               | l'app lancée au démarrage       |
| NickelMenu                 | un mod qui ajoute des boutons à Nickel           | une extension Chrome            |
| BusyBox                    | `ls`, `cat`, `sh`... en un seul binaire          | les outils du shell             |
| `/dev`, `/sys`             | des portes vers le kernel, pas de vrais fichiers | des routes d'API                |
| `init`                     | le premier programme lancé, parent de tous       | le point d'entrée, `index.js`   |
| U-Boot                     | charge le kernel au démarrage                    | ce qui lance le serveur         |
| Système de fichiers racine | le dossier `/` complet d'un OS                   | l'image Docker sans le kernel   |
| Waveforms                  | comment faire passer l'encre du blanc au noir    | rien d'équivalent               |
| Framebuffer                | l'écran sous forme de tableau de pixels          | un `<canvas>`                   |
| RTC                        | la puce horloge, qui tourne pendant la veille    | un `setTimeout` matériel        |
| Compilation croisée        | compiler sur Mac pour un processeur ARM          | un build pour une autre cible   |
| Binaire statique           | embarque toutes ses dépendances                  | un bundle sans `node_modules`   |

## Parler au matériel

| Besoin                     | Fichier                                |
| -------------------------- | -------------------------------------- |
| Dessiner                   | `/dev/fb0`                             |
| Lire l'heure               | `/sys/class/rtc/rtc0/since_epoch`      |
| Programmer un réveil       | `/sys/class/rtc/rtc0/wakealarm`        |
| Dormir (écrire `mem`)      | `/sys/power/state`                     |
| Lire l'état de la batterie | `/sys/class/power_supply/mc13892_bat/` |

## Ce que j'ai appris en me trompant

1. **758 ≠ 768.** L'écran affiche 758 px de large, mais chaque ligne en occupe 768 en
   mémoire (le _stride_).
2. **Changer les pixels ne suffit pas.** Sur de l'e-ink, il faut aussi demander un
   rafraîchissement. Ensuite, l'image reste sans consommer d'énergie.
3. **Un seul driver peut bloquer la veille.** Ici, l'écran : son alimentation met
   plusieurs secondes à se couper après un dessin. Il faut attendre avant de dormir.
4. **Le premier coupable n'était pas le bon.** On accusait Nickel, mais les refus ont
   continué sans lui. Il fallait quand même l'arrêter, car il gère aussi la veille.
5. **Un test réussi une fois ne prouve pas grand-chose.** La veille a marché au premier
   essai, puis plus du tout.
6. **L'e-ink garde l'image même pendant un redémarrage.** Sans retour visuel, un bouton
   qui marche a l'air cassé.
7. **Le disque du Mac ne suffit pas pour compiler Linux.** Il confond les majuscules et
   les minuscules dans les noms de fichiers. D'où le volume Docker.
8. **Même Quill OS utilise le kernel de Kobo.** Se passer de Nickel, oui. Se passer des
   drivers du fabricant, non : personne ne semble les avoir réécrits.

## Où on en est

Le tableau, sur le système Kobo :

- [x] Sauvegarde complète de la carte (`.img`)
- [x] Dessiner sur l'écran e-ink
- [x] Dessiner, dormir, se réveiller sans Nickel : 14 cycles d'une minute sur 14
- [x] Lumière éteinte, bouton d'alimentation

Notre OS :

- [x] Un système minimal (1,5 Mo, contre 173 Mo chez Kobo), essayé dans Docker
- [x] Notre kernel compilé : `3.0.35-encrier`, 1,8 Mo
- [x] Démarrer notre système avec le kernel Kobo, puis avec le nôtre
- [x] Écran de réglages tactile : date, fréquence, lancement
- [x] Une nuit de test : 762 réveils à l'heure sur 762, charge vérifiée
- [x] Cinq œuvres : `arcs`, `density`, `loops`, `metal`, `tension`
- [ ] Consommation en veille : test de quelques jours, une œuvre par heure
- [ ] S'éteindre vraiment entre deux œuvres (le kernel coupe le réveil, à modifier)
- [ ] Un terminal par USB pour débugger

## Les œuvres

Une date donne une **graine**, et la graine décide de tout : quelle œuvre, puis chaque
détail. Même graine, même image, même après un redémarrage. Rien n'est stocké.

Une œuvre = un fichier dans `src/art/works/` et une ligne dans `src/art/gallery.h`. Les
outils communs (formes, bruit de Perlin, machine à écrire) sont dans `src/art/tools/`.

**Une œuvre, une idée.** Les mélanger toutes dans une même image était horrible. Et un
beau croquis ne suffit pas : il faut que l'œuvre change vraiment d'une graine à l'autre.

## Choix techniques

- **Notre propre système**, sans Nickel, sur une deuxième microSD. La carte d'origine
  reste intacte : c'est le retour en arrière.
- **Un changement à la fois :** d'abord notre système avec le kernel Kobo, puis notre
  kernel. Sinon, impossible de savoir ce qui a cassé.
- **Kernel : les sources de Quill OS** pour la N236. Pas Quill en entier, c'est une
  liseuse complète.
- **La zone cachée vient de la carte de chacun.** Elle contient des données
  propriétaires et propres à l'appareil : on ne la distribue pas.

## Commandes

```sh
make preview    # chaque œuvre, sur le Mac
make gallery    # toutes les œuvres, 5 graines chacune
make os         # construit notre système
make os-shell   # entre dedans, sur le Mac
make kernel     # compile le kernel
make image      # fabrique l'image de la microSD
make flash DISK=disk18   # écrit l'image sur la carte (efface tout)
```

## Sources

- [FBInk](https://github.com/NiLuJe/FBInk) : format du rafraîchissement e-ink
- [KOReader](https://github.com/koreader/koreader) : méthode de mise en veille
- [NickelMenu](https://pgaskin.net/NickelMenu) : lancer un programme depuis Nickel
- [MobileRead](https://wiki.mobileread.com/wiki/Aura) : différences entre V1 et V2
- [Quill OS](https://github.com/Quill-OS/kernel) : sources du kernel et compilateur
