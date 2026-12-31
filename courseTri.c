/*
	courseTri.c : trois tris font la course avec les memes valeurs
	bulle, Shell (Kernighan et Ritchie) et Hoare

	ESPACE : pause, ou nouvelle course quand les trois ont fini
	ECHAP : quitter

	Chaque tri est fait d'un coup, en notant ses pas (un pas = une
	comparaison ou un echange). On rejoue ensuite les pas a l'ecran.
*/

#include "raylib.h"

#define N	50		/* nombre de barres */
#define NTRI	3		/* nombre de tris */
#define MAXPAS	4000		/* largement assez pour 50 barres */
#define VITESSE	2		/* pas joues a chaque image */

static int	tab[NTRI][N];		/* un tableau par tri */
static int	pasi[NTRI][MAXPAS];	/* les pas notes : on echange i et j */
static int	pasj[NTRI][MAXPAS];	/* (i = j pour une comparaison) */
static int	npas[NTRI];		/* nombre de pas notes */
static int	joue[NTRI];		/* nombre de pas deja rejoues */
static int	cour;			/* tri en train d'etre note */

static void	noter(i,j)
int i,j;
{
if(npas[cour] < MAXPAS)	{
	pasi[cour][npas[cour]] = i;
	pasj[cour][npas[cour]] = j;
	npas[cour] ++;
	}
}

static int	comp(a,b)
int a,b;
{
noter(0,0);
return(a - b);
}

static void	permute(t,i,j)
int *t,i,j;
{
int	tampon;

tampon = t[i];
t[i] = t[j];
t[j] = tampon;
}

static void	echange(t,i,j)
int *t,i,j;
{
noter(i,j);
permute(t,i,j);
}

/* ---------------------------- les trois tris ---------------------------- */

static void	bulle(t,dim)
int *t,dim;
{
int	i,j;

for(i = dim - 1;i > 0;i --)
	for(j = 0;j < i;j ++)
		if(comp(t[j],t[j + 1]) > 0)
			echange(t,j,j + 1);
}

static void	shellgap(t,dim)
int *t,dim;
{
int	gap,i,j;

for(gap = dim / 2;gap > 0;gap /= 2)
	for(i = gap;i < dim;i ++)
		for(j = i - gap;j >= 0 && comp(t[j],t[j + gap]) > 0;j -= gap)
			echange(t,j,j + gap);
}

static void	triH(t,gauche,droite)
int *t,gauche,droite;
{
int	ig,id,piv;

if(gauche >= droite)
	return;
ig = gauche;
id = droite;
piv = t[(gauche + droite) / 2];
while(ig <= id)	{
	while(comp(t[ig],piv) < 0)
		ig ++;
	while(comp(t[id],piv) > 0)
		id --;
	if(ig <= id)	{
		if(ig < id)
			echange(t,ig,id);
		ig ++;
		id --;
		}
	}
triH(t,gauche,id);
triH(t,ig,droite);
}

static void	hoare(t,dim)
int *t,dim;
{
triH(t,0,dim - 1);
}

/* ------------------------------- la course ------------------------------ */

static char	*nom[NTRI] = { "BULLE", "SHELL", "HOARE" };

static void	depart()
{
int	i,*hasard;

hasard = LoadRandomSequence(N,1,N);		/* 1 a N, dans le desordre */
for(cour = 0;cour < NTRI;cour ++)	{
	npas[cour] = joue[cour] = 0;
	for(i = 0;i < N;i ++)
		tab[cour][i] = hasard[i];
	}
cour = 0;	bulle(tab[0],N);
cour = 1;	shellgap(tab[1],N);
cour = 2;	hoare(tab[2],N);
for(cour = 0;cour < NTRI;cour ++)		/* on remet le desordre */
	for(i = 0;i < N;i ++)
		tab[cour][i] = hasard[i];
UnloadRandomSequence(hasard);
}

static void	avance()
{
int	k,v;

for(k = 0;k < NTRI;k ++)
	for(v = 0;v < VITESSE && joue[k] < npas[k];v ++)	{
		permute(tab[k],pasi[k][joue[k]],pasj[k][joue[k]]);
		joue[k] ++;
		}
}

static int	termine()
{
int	k;

for(k = 0;k < NTRI;k ++)
	if(joue[k] < npas[k])
		return(0);
return(1);
}

static void	dessine()
{
int	k,i,x,fini;

BeginDrawing();
ClearBackground(RAYWHITE);
for(k = 0;k < NTRI;k ++)	{
	x = 13 + k * 262;
	fini = (joue[k] == npas[k]);
	DrawText(nom[k],x + (N * 5 - MeasureText(nom[k],20)) / 2,20,20,
		fini ? DARKGREEN : DARKGRAY);
	for(i = 0;i < N;i ++)
		DrawRectangle(x + i * 5,430 - tab[k][i] * 7,4,tab[k][i] * 7,
			fini ? DARKGREEN : MAROON);
	}
EndDrawing();
}

int	main()
{
int	arret = 0;

SetConfigFlags(FLAG_WINDOW_HIGHDPI);	/* toute la fenetre sur un ecran Retina */
InitWindow(800,450,"Course de tris");
SetTargetFPS(60);
depart();
while(!WindowShouldClose())	{
	if(IsKeyPressed(KEY_SPACE))	{
		if(termine())
			depart();
		else
			arret = !arret;
		}
	if(!arret)
		avance();
	dessine();
	}
CloseWindow();
return(0);
}
