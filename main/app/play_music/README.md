# play_music — EchoEar / LVGL 9.4

Application sur la structure de test_devices : cinq boutons crees avec
for (uint8_t i = 0; i < 5; ++i), nommes musci_1 a musci_5.
L'orthographe musci est conservee telle que demandee.

RETURN est conserve a y=360, taille 360x47, avec action_return_call sur
LV_EVENT_RELEASED. Faire defiler verticalement pour y acceder sur 360x360.
Tous les namespaces sont proteges par #ifdef __cplusplus.

## Integration

Copier play_music/ dans main/app/.
Ajouter dans main/ui_manager/app_declaration.h :

```cpp
#include "app/play_music/play_music.h"
```

Dans init_local_manager(), ajouter la declaration sur un indice libre :

```cpp
f_app_play_music::get_app_declaration(&list_app[INDICE_LIBRE]);
```

Remplacer INDICE_LIBRE par un indice reel et adapter NUMBER_OF_APP au nombre
exact d'applications declarees, sans laisser de case non initialisee.
Le GLOB_RECURSE de main/CMakeLists.txt du projet observe couvre app/*.cpp,
y compris les fichiers ui/. Lancer idf.py reconfigure puis idf.py build.
Activer LV_USE_BUTTON et LV_USE_LABEL. Conserver l'initialisation LVGL existante.
Ne pas redefinir action_return_call : elle est fournie par le gestionnaire.

## Evenement des boutons

Dans event_play_music.cpp, action_play_music recupere un numero de 1 a 5 depuis
lv_event_get_user_data(). Les ID sont stockes dans un tableau statique, jamais
avec un pointeur vers la variable locale i de la boucle.
Pour l'instant, l'appui affiche seulement le numero dans les logs ESP_LOGI.
Aucune lecture MP3 n'est lancee. Pour la relier au module D_speaker, envoyer le
numero de piste vers une tache audio avec une queue FreeRTOS ; ne pas appeler
D_speaker_play_mp3 directement ici, car cette fonction est bloquante.

## Verification

Les quatre sources C++ compilent en objets ESP32-S3 avec le compilateur Xtensa,
les vrais en-tetes et les options du projet Echoear_base (ESP-IDF 6.1).
La syntaxe UI est aussi verifiee avec g++ C++17 et les en-tetes LVGL 9.4.
Linkage complet du firmware et essai sur appareil restent a effectuer.
