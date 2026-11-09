# app_companion — EchoEar / LVGL 9.4

Application C++ derivee de la structure de test_devices, pour ecran 360 x 360.
Un bouton tactile « Changer d'emotion » parcourt quatre etats en boucle :

1. Joyeux : yeux turquoise en arcs, sourire rose, petits bonds et clignements.
2. Amoureux : yeux en coeurs roses qui palpitent et sourire turquoise.
3. Triste : yeux turquoise tombants, bouche triste et larme bleue qui descend.
4. Endormi : yeux fermes, petite bouche ronde, respiration douce et Z flottant.

Style robot minimal sur fond bleu nuit, sans tete ronde ni phrase sous le visage.
Les formes sont dessinees directement avec les primitives LVGL, sans bitmap.
Tous les namespaces sont proteges par #ifdef __cplusplus ; les en-tetes peuvent
etre inclus depuis C (l'API applicative reste en C++).

Le bouton Retour utilise action_return_call fourni par le gestionnaire existant.
Comme dans test_devices, RETURN occupe 360 x 47 pixels a y=360.
Faire defiler verticalement pour y acceder sur un ecran de hauteur 360.
L'emotion est conservee lors d'un retour au menu, tant que l'ecran existe.
Aucune image externe, police emoji, allocation applicative ou tache supplementaire.
LVGL gere les allocations des objets et du timer (25 images/s).
Le timer se met en pause lorsque l'ecran est quitte et est detruit avec lui.

## Installation dans Echoear_base

Copier le dossier app_companion dans main/app/.
Le CMakeLists.txt observe utilise deja GLOB_RECURSE avec app/*.cpp :
il couvre les sources du nouveau dossier et de ui/. Relancer la configuration :

```sh
idf.py reconfigure
idf.py build
```

Dans main/ui_manager/app_declaration.h, ajouter :

```cpp
#include "app/app_companion/app_companion.h"
```

Dans init_local_manager() de main/ui_manager/ui_manager.cpp, conserver les
applications existantes et ajouter un emplacement libre. Dans le projet observe,
les indices 0 et 1 sont occupes :

```cpp
f_app_companion::get_app_declaration(&list_app[2]);
```

Porter NUMBER_OF_APP a 3 dans sa definition (chercher dans ui_manager.h).
Si d'autres applications ont ete ajoutees, adapter cet indice et le nombre total.
Le nom utilise un tableau char statique compatible avec le champ char *name du
projet observe, ainsi qu'avec une version const char *name.
Ne pas redefinir action_return_call : cette fonction appartient au gestionnaire.

## Configuration LVGL

Conserver les pilotes et l'initialisation existants. Activer LV_USE_BUTTON,
LV_USE_LABEL, ainsi que le dessin des lignes, rectangles et triangles dans le
backend de rendu LVGL (actives dans la configuration logicielle par defaut). Une police LV_FONT_DEFAULT suffit.
L'animation utilise son propre timer LVGL ; aucun ajout dans la boucle ui_tick
n'est necessaire. Le gestionnaire LVGL existant doit continuer de tourner.
Les fichiers UI sont manuels : ne pas les remplacer par une regeneration EEZ.

## API facultative

```cpp
#include "app/app_companion/app_companion.h"
f_app_companion::set_emotion(f_app_companion::AMOUREUX);
```

set_emotion accepte aussi JOYEUX, TRISTE et ENDORMI ; les valeurs hors plage sont
ignorees. Peut etre appelee avant le premier lancement pour choisir l'etat initial.
get_emotion() retourne l'etat courant. Appeler ces fonctions depuis la tache LVGL
ou sous le verrou LVGL du projet, jamais depuis une interruption.

## Verification

Verification syntaxique C++17 effectuee avec g++ et les vrais en-tetes LVGL du
projet fourni (LV_CONF_SKIP pour la configuration hote), ainsi que app_type.h.
Compilation en objets effectuee avec les memes en-tetes et -Wall -Wextra.
Inclusion de app_companion.h verifiee depuis C11, avec les memes en-tetes LVGL.
Le firmware ESP-IDF complet et le rendu sur materiel ne sont pas testes ici.
Sur l'appareil, verifier les quatre transitions, le retour au menu puis la
reouverture, et le positionnement sur l'ecran reel.
