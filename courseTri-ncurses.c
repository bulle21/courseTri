/*
	courseTri-ncurses.c : la course de tris, dans le terminal
	bulle, Shell (Kernighan et Ritchie) et Hoare

	ESPACE : pause, ou nouvelle course quand les trois ont fini
	Q ou ECHAP : quitter

	Chaque tri est fait d'un coup, en notant ses pas (un pas = une
	comparaison ou un echange). On rejoue ensuite les pas a l'ecran.
*/

#include <curses.h>
#include <stdlib.h>
#include <time.h>

#define N	20		/* nombre de barres, et hauteur de la plus grande */
#define NTRI	3		/* nombre de tris */
#define MAXPAS	1000		/* largement assez pour 20 barres */
#define DELAI	30		/* millisecondes entre deux pas */
#define LARG	80		/* taille minimale du terminal */
#define HAUT	24
#define VERT	(N + 1)		/* numero de couleur du nom, quand c'est trie */

static int	tab[NTRI][N];		/* un tableau par tri */
static int	pasi[NTRI][MAXPAS];	/* les pas notes : on echange i et j */
static int	pasj[NTRI][MAXPAS];	/* (i = j pour une comparaison) */
static int	npas[NTRI];		/* nombre de pas notes */
static int	joue[NTRI];		/* nombre de pas deja rejoues */
static int	cour;			/* tri en train d'etre note */

/* une couleur par valeur, du rouge au violet */
static int	arc[N] = { 196,202,208,214,220,226,190,118,82,46,
			47,49,51,45,39,33,27,57,93,165 };	/* 256 couleurs */
static int	simple[6] = { COLOR_RED,COLOR_YELLOW,COLOR_GREEN,
			COLOR_CYAN,COLOR_BLUE,COLOR_MAGENTA };	/* 8 couleurs */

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
int	i,hasard[N];

for(i = 0;i < N;i ++)
	hasard[i] = i + 1;
for(i = N - 1;i > 0;i --)			/* 1 a N, dans le desordre */
	permute(hasard,i,rand() % (i + 1));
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
}

static void	avance()
{
int	k;

for(k = 0;k < NTRI;k ++)
	if(joue[k] < npas[k])	{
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

static void	dessine(arret)
int arret;
{
int	k,i,y,x,nomtrait,trait;

erase();
for(k = 0;k < NTRI;k ++)	{
	x = 4 + k * 26;
	nomtrait = A_BOLD;
	if(joue[k] == npas[k] && has_colors())
		nomtrait |= COLOR_PAIR(VERT);
	attron(nomtrait);
	mvaddstr(0,x + (N - 5) / 2,nom[k]);		/* 5 lettres */
	attroff(nomtrait);
	for(i = 0;i < N;i ++)	{
		trait = has_colors() ? COLOR_PAIR(tab[k][i]) : A_REVERSE;
		attron(trait);
		for(y = 0;y < tab[k][i];y ++)
			mvaddch(HAUT - 3 - y,x + i,' ');
		attroff(trait);
		}
	}
if(termine())
	mvaddstr(HAUT - 1,4,"ESPACE : nouvelle course   Q : quitter");
else if(arret)
	mvaddstr(HAUT - 1,4,"PAUSE   ESPACE : reprendre   Q : quitter");
else
	mvaddstr(HAUT - 1,4,"ESPACE : pause   Q : quitter");
refresh();
}

int	main()
{
int	i,c,arret = 0;

srand((unsigned) time((time_t *) 0));
initscr();
if(LINES < HAUT || COLS < LARG)	{
	endwin();
	printf("Il faut un terminal d'au moins %d x %d\n",LARG,HAUT);
	return(1);
	}
cbreak();
noecho();
curs_set(0);
timeout(DELAI);				/* getch() attend DELAI, pas plus */
if(has_colors())	{
	start_color();
	use_default_colors();		/* -1 : la couleur du terminal */
	for(i = 0;i < N;i ++)
		init_pair(i + 1,-1,COLORS >= 256 ? arc[i] : simple[i * 6 / N]);
	init_pair(VERT,COLOR_GREEN,-1);
	}
depart();
dessine(arret);
while((c = getch()) != 'q' && c != 'Q' && c != 27)	{
	if(c == ' ')	{
		if(termine())
			depart();
		else
			arret = !arret;
		}
	if(!arret)
		avance();
	dessine(arret);
	}
endwin();
return(0);
}
