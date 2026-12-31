# courseTri

Des tris font la course, en C : deux programmes avec raylib, un dans le terminal avec ncurses.
*Sorting algorithms racing, in C: two programs with raylib, one in the terminal with ncurses.*

| Programme / Program | Affichage / Display | Tris / Sorts | Style |
|---|---|---|---|
| `courseTri` | raylib | bulle, Shell, Hoare | C K&R |
| `courseTri-ncurses` | terminal | bulle, Shell, Hoare | C K&R |
| `course-tris` | raylib | bulle, insertion, Hoare | C99 |

![courseTri](captures/courseTri.png)

![courseTri-ncurses](captures/courseTri-ncurses.png)

![course-tris](captures/course-tris.png)

## Français

Trois tris partent des mêmes valeurs mélangées. Chaque comparaison et chaque échange compte pour un pas, et les trois avancent au même rythme.

Le tri Shell vient du livre de Brian Kernighan et Dennis Ritchie, *Le langage C*. `courseTri` et `courseTri-ncurses` sont écrits en C dans le style de la première édition (K&R).

### Touches

- `courseTri` et `courseTri-ncurses` : **Espace** met en pause, ou lance une nouvelle course quand les trois ont fini. **Échap** quitte (ou **Q** dans le terminal).
- `course-tris` : **1**, **2**, **3** choisissent les valeurs de départ (au hasard, presque triées, à l'envers), **Haut** et **Bas** la vitesse, **Espace** la pause, **Échap** quitte.

### Compiler

Il faut un compilateur C, `make`, ncurses et [raylib](https://www.raylib.com) 5.0 ou plus récent :

```sh
make                         # les trois programmes
make ncurses                 # la version terminal seulement, sans raylib
make RAYLIB=/autre/dossier   # si raylib n'est pas dans /usr/local
```

Sous Linux, il faut aussi les fichiers de développement de X11 et d'OpenGL. La version terminal demande une fenêtre d'au moins 80 × 24.

## English

Three sorts start from the same shuffled values. Each comparison and each swap counts as one step, and all three move at the same pace.

The Shell sort comes from *The C Programming Language* by Brian Kernighan and Dennis Ritchie. `courseTri` and `courseTri-ncurses` are written in the C style of its first edition (K&R).

### Keys

- `courseTri` and `courseTri-ncurses`: **Space** pauses, or starts a new race once all three are done. **Esc** quits (or **Q** in the terminal).
- `course-tris`: **1**, **2**, **3** choose the starting values (random, nearly sorted, reversed), **Up** and **Down** the speed, **Space** pauses, **Esc** quits.

### Building

You need a C compiler, `make`, ncurses and [raylib](https://www.raylib.com) 5.0 or later:

```sh
make                         # all three programs
make ncurses                 # terminal version only, without raylib
make RAYLIB=/other/folder    # if raylib is not in /usr/local
```

On Linux you also need the X11 and OpenGL development files. The terminal version needs a window of at least 80 × 24.

## Licence / License

zlib, voir / see [LICENSE](LICENSE).
