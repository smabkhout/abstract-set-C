# RÃ©ponses aux questions sur la mise en Å“uvre d'un TAD

Travail Ã  effectuer en binÃ´me: 
Mabkhout/Salah-Eddine, Dammou/Adam

## Prototypes des fonctions en langage C

### TAD

1. Ã€ quoi fait rÃ©fÃ©rence le terme *abstrait* dans le concept de ``Type Abstrait de DonnÃ©es''?

%

%

2. Quel aspect diffÃ©rentie les mises en Å“uvre d'un TAD?

%

%

3. Pourquoi chercher Ã  Ã©crire un algorithme (ou Ã  le programmer en langage C) Ã  partir d'un TAD?

%
rÃ©pondre entre ces deux balises
%

4. Dans la mise en Å“uvre que vous avez rÃ©alisÃ©e, pourquoi mettre le tableau dans une structure au lieu de l'utiliser directement comme paramÃ¨tre, par exemple: `int set__add(int * s, int i)`?

%
rÃ©pondre entre ces deux balises
%

### set__is_empty

1. Donner les prototypes de la fonction `set__is_empty` correspondant aux deux passages de paramÃ¨tres possibles.

%
rÃ©pondre entre ces deux balises
%

2. Sur un exemple, montrer qu'il est prÃ©fÃ©rable d'avoir un passage par adresse pour le paramÃ¨tre d'entrÃ©e.

%
rÃ©pondre entre ces deux balises
%

3. Pourquoi le passage par adresse ne correspond pas Ã  la description (au comportement) de cette opÃ©ration dans le TAD? Justifier l'utilisation du mot-clÃ© `const` dans le prototype de la fonction.

%
rÃ©pondre entre ces deux balises
%

### set__add

1. Pourquoi est-il possible, en langage C, d'avoir un prototype de la fonction `set__add` qui n'a pas de valeur de retour?

%
rÃ©pondre entre ces deux balises
%

2. Pourquoi avoir choisi de retourner une valeur entiÃ¨re? Lister tous les cas d'utilisation que vous avez mis en Å“uvre.

%
rÃ©pondre entre ces deux balises
%

### set__empty

La fonction `set__empty` initialise un ensemble vide.

1. Le TAD n'indique pas le mode d'allocation mÃ©moire. Deux modes sont possibles: allocation par le TAD ou allocation par l'utilisateur du TAD. Il y a alors trois prototypes possibles pour la fonction:

```c
struct set * set__empty();

struct set set__empty();

void set__empty(struct set *);
```

Ã€ quel mode d'allocation mÃ©moire correspond chacun de ces prototypes? Montrer qu'avec le premier prototype une allocation sur la pile n'est pas correcte.

%
rÃ©pondre entre ces deux balises
%

2. On choisit que l'allocation des `struct set` soit *faite par l'utilisateur du TAD*. Par exemple dans la fonction `main`:
```c
int main() {
    struct set s = set__empty();
    set__add(&s, 64);
    set__free(&s);
    return 0;
}
```

Expliquer pourquoi le compilateur doit connaÃ®tre la dÃ©finition de `struct set` afin de compiler la fonction `main` ci-dessus.

%
rÃ©pondre entre ces deux balises
%

3. Ã‰crire un exemple d'utilisation des deux derniers prototypes, et donner leurs avantages et inconvÃ©nients.

%
rÃ©pondre entre ces deux balises
%