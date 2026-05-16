demo fait sous macos, j'ai adapté le makefile, à adapter pour linux
# 64k ?

normalment si upx sous ubuntu la taille est respecté environ 25ko pour le binnaire 64k

# Compilation macOS
Remplacer dans le Makefile :
LDFLAGS = -lm -Wl,-dead_strip -Wl,-x
par :
LDFLAGS = -lm -Wl,--gc-sections -Wl,-init,main

et si besoins 
zsh par bash

FICHIER README DE BASE:

```
*      ****  *   ***
**     *   * *  *   *
* *    *   * *  *   *
****   ****  *   ***   
*   *  *     *  *   *
*    * *     *   ***
```

# Dépendances 

Pour compilation (`make` à partir du source) :

- à installer par gestionnaire de packages : libSDL2, libSDL2_mixer, libSDL2_ttf, libz et upx ;
- à installer à partir du source : libGL4Dummies, voir https://github.com/noalien/GL4Dummies.

# Compilation
```
make
cd bin
./64k
```

# Déjà compilé :

Le code est déjà compilé et les binaries ubuntu-22 x86-64 se trouvent dans `<METTRE VOTRE ARCHIVE PRECOMPILEE>`

FICHIER README MODIFICATION:

musique: Das Wohltemperierte Clavier I, Praeludium IV
by J. S. Bach (1685–1750)
licence: Public Domain
frome : mutopiaproject.org

https://www.mutopiaproject.org/cgibin/make-table.cgi?collection=bachwtk&preview=1


readme template: Farès Belhadj - expreg.org
