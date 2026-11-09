# test_devices — EchoEar / LVGL 9.4

Menu ouvrable/repliable avec liste de noms, sans boutons pour les entrees.
RETURN conserve a y=360 avec action_return_call sur LV_EVENT_RELEASED.
Defilement vertical dans le panneau pour les longues listes.
Indentation : 4 espaces, accolades sur ligne separee.

## Donnees

src/test_devices_labels.h expose une API C independante des headers LVGL.
Structure : uint8_t id; char name[32]; soit 33 octets par entree.
16 entrees maximum, tableau de 528 octets et compteur uint8_t de 1 octet.
Les ID 0 a 255 sont tous utilisables. Aucun ID n'est reserve comme sentinelle.
Nom non vide : 31 octets maximum, plus terminateur nul.
Les noms UTF-8 sont limites en octets, pas en nombre de caracteres.
Les doublons d'ID sont refuses; des noms identiques avec des ID differents sont permis.
Suppression par ID; les entrees restantes conservent leur ordre d'ajout.
La chaine est copiee : le buffer fourni peut etre reutilise apres l'appel.
La liste est initialement vide et n'est pas sauvegardee apres redemarrage.

Les champs, compteurs et retours de l'API sont uint8_t ou char (1 octet).
La structure contient seulement ces champs, sans pointeur.
Les pointeurs d'arguments et objets LVGL gardent leur taille native.
Le tableau n'utilise pas malloc; LVGL alloue ses objets et textes normalement.

## Appels depuis C

```c
#include "app/test_devices/src/test_devices_labels.h"

void prepare_devices(void)
{
    uint8_t result;

    result = test_devices_add_label(1, "Ventilateur");

    if (result != TEST_DEVICES_OK)
    {
        // Traiter le code d'erreur.
    }

    test_devices_add_label(2, "Pompe");
    test_devices_add_label(3, "Capteur");

    test_devices_remove_label(2);
}
```

Fonctions :
- test_devices_add_label(id, name) : ajoute a la fin.
- test_devices_remove_label(id) : supprime par ID.
- test_devices_clear_labels() : vide la liste.
- test_devices_label_count() : retourne le nombre d'entrees.
- test_devices_get_label(index, &entry) : copie une entree par index (0 a count-1).

Codes uint8_t : OK=0, INVALID_NAME=1, DUPLICATE_ID=2, FULL=3,
NOT_FOUND=4, INVALID_INDEX=5. Les appels refuses ne modifient pas la liste.

Les modifications rafraichissent directement les objets si l'UI existe.
Appeler depuis la tache LVGL ou sous le verrou LVGL de ton projet.
L'API n'est pas thread-safe : serialiser aussi les lectures avec les modifications.
Ne pas appeler depuis une interruption. Avant creation de l'UI, les donnees sont
simplement stockees; elles seront affichees au lancement de l'application.

## Integration

Copier test_devices dans main/app/ en remplacant la version precedente.
Le GLOB_RECURSE existant doit contenir :

```cmake
    "app/test_devices/*.c"
    "app/test_devices/*.cpp"
```

GLOB_RECURSE inclut aussi src/test_devices_labels.c et les sources ui/.
Relancer la configuration CMake pour detecter le nouveau fichier C.

Dans manager/ui_manager/app_declaration.h :

```cpp
#include "app/test_devices/test_devices.h"
```

Dans init_local_manager(), utiliser un emplacement valide et libre :

```cpp
f_app_test_devices::get_app_declaration(&list_app[0]);
```

Cet exemple remplace l'application de l'emplacement 0. Adapter NUMBER_OF_APP
si un nouvel emplacement est ajoute.
Dans app_type.h, le champ name doit etre const char *name;.
Le callback action_return_call est fourni par le gestionnaire existant,
ne pas le redefinir dans cette application.
LV_USE_BUTTON, LV_USE_LABEL et LV_USE_FLEX doivent etre actives.
Les pilotes et l'initialisation LVGL restent ceux du projet.
Le code UI est manuel; une regeneration EEZ peut l'ecraser.

## Verification

Includes, declarations des callbacks, bornes de stockage et structure verifies
statiquement. Compilation tentee avec GCC Xtensa installe, mais le compilateur
ne demarre pas (erreur Windows de repositionnement de DLL).
Compilation complete et essai sur EchoEar restent a effectuer.
