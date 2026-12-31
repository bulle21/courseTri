# courseTri

![Trois tris font la course / Three sorts racing](capture.png)

## Français

Trois tris font la course sur les mêmes 50 valeurs, mélangées au hasard : bulle, Shell et Hoare (tri rapide). Chaque comparaison et chaque échange compte pour un pas, et les trois avancent au même rythme. Un tri passe au vert quand il a fini.

- **Espace** : pause, ou nouvelle course quand les trois ont fini
- **Échap** : quitter

Le tri Shell vient du livre de Brian Kernighan et Dennis Ritchie, *Le langage C*. Le programme est écrit en C dans le style de la première édition (K&R).

### Compiler

Il faut un compilateur C, `make` et [raylib](https://www.raylib.com) 5.0 ou plus récent. Sur Mac comme sous Linux :

```sh
make
./courseTri
```

raylib est cherchée dans `/usr/local`. Si elle est ailleurs :

```sh
make RAYLIB=/autre/dossier
```

Sous Linux, il faut aussi les fichiers de développement de X11 et d'OpenGL.

## English

Three sorts race on the same 50 shuffled values: bubble, Shell and Hoare (quicksort). Each comparison and each swap counts as one step, and all three move at the same pace. A sort turns green when it is done.

- **Space**: pause, or new race once all three are done
- **Esc**: quit

The Shell sort comes from *The C Programming Language* by Brian Kernighan and Dennis Ritchie. The program is written in the C style of its first edition (K&R).

### Building

You need a C compiler, `make` and [raylib](https://www.raylib.com) 5.0 or later. On both Mac and Linux:

```sh
make
./courseTri
```

raylib is expected in `/usr/local`. If it is somewhere else:

```sh
make RAYLIB=/other/folder
```

On Linux you also need the X11 and OpenGL development files.

## Licence / License

zlib, voir / see [LICENSE](LICENSE).
