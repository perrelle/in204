Notes de cours complémentaires
==============================

Rappel sur les types d'allocation
---------------------------------

Il y a trois types d'allocation de mémoire en C++ :

- l'allocation des variables locales ;
- l'allocation des variables globales, des variables statiques de fonction et
  des propriétés statiques des classes ;
- l'allocation avec `malloc` ou `new`.

La durée de vie de la mémoire allouée dépend du type d'allocation.

| Allocation |        Début de vie        |         Fin de vie          |
|:----------:|:--------------------------:|:---------------------------:|
|   Locale   |    Entrée dans le bloc     |       Sortie du bloc        |
|  Globale   |     Début du programme     |      Fin du programme       |
| dynamique  | Appel de `malloc` ou `new` | Appel de `free` ou `delete` |

L'allocation dynamique avec `malloc` ou `new` est nécessaire 

- soit parce que la quantité de mémoire à allouer est variable (dépend de
  l'utilisateur ou de l'environnement) ou grande
- soit parce la durée de vie de la mémoire ne coincide pas avec le début et la
  fin du programme ou l'entrée et la sortie d'une fonction / d'un bloc de code.

Par exemple, un éditeur de texte va permettre de créer et détruire un document
à la demande de l'utilisateur, et c'est donc des décisions de celui-ci que
dépend le moment où sont allouées les structures de données permettant de
stocker le document et quand elles doivent être libérées.


Rappels sur la mémoire dynamiquement allouée
--------------------------------------------

L'appel à `new` ou `malloc` réserve des adresses mémoire, mais ne réserve pas
forcément de mémoire physique. Le programme suivant
([alloc1.cpp](exemples/alloc1.cpp)) va allouer une gigantesque quantité de
mémoire sans l'utiliser :

```c++
int main() {
  for (int i = 0; i < 1000000; i++) {
    int *p = new int [0x40000000];
    std::this_thread::sleep_for(1ms);
  }
}
```

Sur une machine de bureau linux standard, on peut voir avec `top` la colonne
`VIRT` (mémoire virtelle allouée) croître très vite, tandis que la colonne `RES`
(mémoire physique réservée) bouge peu. Au bout d'un moment une exception
`std::bad_alloc` va certainement être émise quand l'espace d'adressage sera
rempli.

C'est le système d'exploitation qui choisit à quel moment la mémoire physique
doit être réservée pour le processus qui la demande. Si on commence à écrire
dans la mémoire, alors le système d'exploitation est obligé de réserver la
mémoire ([alloc2.cpp](exemples/alloc2.cpp)).

```c++
int main() {
  for (int i = 0; i < 1000000; i++) {
    int *p = new int [0x40000000];
    std::this_thread::sleep_for(1ms);

    for (size_t j = 0; j < 0x40000000) {
      p[j] = 0;
    }
  }
}
```


Libération de la mémoire
------------------------

Si le programmeur oublie de libérer la mémoire allouée ou ne le fait pas au
bon moment, cela peut conduire à une perturbation du système ou à un crash
du programme.

- `std::bad_alloc` sera levée et provoquera l'arrêt du programme - si elle n'est
  pas rattrapée - lorsqu'il n'est plus possible d'allouer des adresses.

- Le système deviendra instable, lent ou forcera l'arrêt du processus si trop de
  mémoire est réservée en même temps.

Le fait d'avoir de ne pas libérer de la mémoire allouée dynamiquement alors
qu'elle n'est plus utile s'appelle une *fuite de mémoire*.

On doit s'assurer qu'à chaque `new` (respectivement `new []`, `malloc`)
correspond un `delete` (respectivement `delete []`, `free`). Pour corriger ce
problème dans l'exemple précédent, on ajoute `delete [] p` après chaque itération.

```c++
int main() {
  for (int i = 0; i < 1000000; i++) {
    int *p = new int [0x40000000];
    std::this_thread::sleep_for(1ms);

    for (size_t j = 0; j < 0x40000000) {
      p[j] = 0;
    }

    delete [] p
  }
}
```


Pointeurs intelligents
----------------------

Les *pointeurs intelligents* sont une solution en programmation orientée objet
pour ne plus avoir à penser à libérer la mémoire et donc ne plus risquer de
fuite de mémoire. Ils sont implémentés par des classes dont les instances ont
pour rôle 

1. de stocker l'adresse d'une mémoire alloué par new, 
2. d'appeler `delete` lorsque les pointeurs intelligents ver cette mémoire
   sont détruit et
3. de permettre l'accès à la donnée pointée comme on le ferait avec n'importe
   quel pointeur.


### `unique_ptr`

Le plus simple des smart pointers est [`std::unique_ptr`](https://en.cppreference.com/cpp/memory/unique_ptr) qui remplit cette mission lorsque - comme
son nom l'indique - il n'y a besoin que d'un seul pointeur vers la mémoire
allouée. Voici ce que serait l'usage de `std::unique_ptr` pour l'exemple précédent.

```c++
int main() {
  for (int i = 0; i < 100; i++) {
    std::unique_ptr p = std::make_unique<int []>(0x40000000);

    std::this_thread::sleep_for(1ms);

    for (size_t j = 0; j < 0x40000000; j ++) {
      p[j] = 0;
    }
  }
}
```

Ici, `p` vit entre le moment où `make_unique` est appelé et jusqu'à la fin du
bloc dans lequel il est déclaré. C'est donc à la fin du bloc que le destructeur
de `unique_ptr` est appelé pour `p` et que la mémoire est désallouée.


[`std::make_unique`](https://en.cppreference.com/cpp/memory/unique_ptr/make_unique) est une fonction utilitaire qui combine la construction
de l'objet pointé et la construction du pointeur. Autrement dit

```c++
std::unique_ptr p = std::make_unique<C>();
```

est équivalent à

```c++
std::unique_ptr p(new C());
```

La syntaxe d'usage des pointeurs intelligents est la même que celle des
pointeurs, c'est à dire qu'on accès à la donnée pointée à travers l'opérateur
`*` :

```c++
std::unique_ptr p = std::make_unique<int>();
*p = 0;
```

En particulier, si on construit un pointeur intelligent vers une structure ou
une classe, on peut accéder à ses champs ainsi

```c++
std::unique_ptr p = std::make_unique<std::complex>();
std::cout << (*p).real();
```

ou, avec l'opérateur `x->f` :

```c++
std::unique_ptr p = std::make_unique<std::complex>();
std::cout << p->real();
```

Pour permettre cette syntaxe, la classe `std::unique_ptr` surcharge les
opérateurs `*` et `->` ainsi que l'opérateur `[]`, très utile quand il s'agit
d'un pointeur sur un tableau.

Pour mieux comprendre ce que font les `unique_ptr`, prenons l'exemple suivant
([unique_ptr.cpp](exemples\unique_ptr.cpp)) :

```c++
class C {
public:
  int x;

  C() {
    std::cout << "C::C()" << std::endl;
  }

  ~C() {
    std::cout << "C::~C()" << std::endl;
  }
};

int main() {
  std::cout << "start of the program" << std::endl;
  
  {
    std::cout << "start of the block" << std::endl;
    std::unique_ptr p = std::make_unique<C>();
    p->x = 0;
    std::cout << "end of the block" << std::endl;
  }

  std::cout << "end of the program" << std::endl;
}
```

L'exécution de ce programme va, dans l'ordre

1. appeler la fonction `main`
2. afficher "start of the program" ;
3. entrer dans le bloc intérieur ;
4. afficher "start of the block" ;
5. allouer de la mémoire pour une instance de `C` ;
6. construire l'instance de `C` et afficher "C::C()";
7. construire un smart pointer pour lui affecter l'adresse de l'instance ;
8. affecter `0` au champ `x` de l'instance
9. afficher "end of the block" ;
10. sortir du bloc ;
11. appeler le destructeur du smart pointer ;
12. appeler le destructeur de l'instance de C et afficher "C::~C()";
13. désallouer la mémoire de l'instance de C
15. afficher "end of the program".


### `shared_ptr`

Lorsqu'on a besoin de plusieurs pointeurs sur une mémoire allouée, par exemple
parce qu'on veut partager cette mémoire entre plusieurs threads, `unique_ptr` ne
convient plus. En effet, il est interdit de copier un `unique_ptr` ; le faire
provoquera une erreur de compilation.

Avec `clang++`, essayer de compiler

```c++
std::unique_ptr p1 = std::make_unique<int>();
std::unique_ptr p2 = p1;
```

donnera

```
alloc2.cpp:17:19: error: call to deleted constructor of 'std::unique_ptr<int>'
   17 |   std::unique_ptr p2 = p1;
      |                   ^    ~~
```

À la place, on peut utiliser des
[`std::shared_pointer`](https://en.cppreference.com/cpp/memory/shared_ptr)

```c++
std::shared_ptr p1 = std::make_shared<int>();
std::shared_ptr p2 = p1;
```

Similairement aux `unique_ptr`, les `shared_ptr` permettent la manipulation d'un
pointeur sur un objet dynamiquement alloué et s'occupent de désallouer
automatiquement quand tous les pointeurs sur un objet sont détruits.

Pour savoir quand il faut détruire un objet, les shared ptr maintiennent un
*compteur de référence* qui compte combien de pointeurs sont encore en vie.
Ce n'est que lorsque ce compteur atteint zéro que le pointeur est détruit.

On peut consulter la valeur du compteur de référence grâce à la méthode
`use_count`. Le programme suivant

```c++
int main() {
  std::shared_ptr p1 = std::make_shared<int>();
  std::cout << p1.use_count() << std::endl;

  {
    std::shared_ptr p2 = p1;
    std::cout << p1.use_count() << std::endl;
  }

  std::cout << p1.use_count() << std::endl;
}
```

affichera

```
1
2
1
```


### `weak_ptr`

Le comptage de référence n'est plus une solution adéquate lorsqu'il y a des
cycles. Prenons l'exemple d'une liste doublement chaînée. Voici une version
erronée de cette structure de donnée :

```c++
template <typename T>
class DoublyLinkedList {
public:
    class Node {
    public:
        T data;
        std::shared_ptr<Node> next;
        std::shared_ptr<Node> prev;
    };

    std::shared_ptr<Node> head;
    std::shared_ptr<Node> tail;
};
```

Pour comprendre le problème de cette version, considérons cette liste à 3
éléments :

```mermaid
flowchart LR
    head([head]) --> N1
    tail([tail]) --> N3

    subgraph Liste doublement chaînée
        N1["Nœud 1<br/><i>ref: 2</i>"] -->|next| N2["Nœud 2<br/><i>ref: 2</i>"]
        N2 -->|next| N3["Nœud 3<br/><i>ref: 2</i>"]

        N2 -->|prev| N1
        N3 -->|prev| N2

        N1 -->|prev| null1((null))
        N3 -->|next| null2((null))
    end
```

Pendant la vie de la Chaque nœud est référencé par deux pointeurs exactement.
Lorsque l'objet `DoublyLinkedList` est détruit, les deux pointeurs `head` et
`tail` sont détruits, mais le compte des références ne tombe pas à zéro pour
autant, puisque les nœuds se référencent toujours mutuellement.

```mermaid
flowchart LR
    subgraph Liste doublement chaînée
        N1["Nœud 1<br/><i>ref: 1</i>"] -->|next| N2["Nœud 2<br/><i>ref: 2</i>"]
        N2 -->|next| N3["Nœud 3<br/><i>ref: 1</i>"]

        N2 -->|prev| N1
        N3 -->|prev| N2

        N1 -->|prev| null1((null))
        N3 -->|next| null2((null))
    end
```

Par conséquent, les nœuds ne sont pas détruits. Pire, ils sont définitivement
inaccessibles car on n'a plus les pointeurs `head` et `tail` pour y accéder.

Ce problème peut être résolu en utilisant des
[`weak_ptr`](https://en.cppreference.com/cpp/memory/weak_ptr). Ils ressemblent
aux `shared_ptr` dans le sens où ils sont des pointeurs vers une mémoire
allouée dont l'adresse est partagée entre plusieurs pointeurs. En revanche, ils
ne participent pas au comptage de référence. Aussi, on peut modifier la classe
`DoublyLinkedList` pour utiliser des `weak_ptr` sur les lien arrière de la liste
et résoudre le problème.

```c++
template <typename T>
class DoublyLinkedListWeak {
public:
    class Node {
    public:
        T data;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;

        explicit Node(T value) : data(std::move(value)) {}
    };

    std::shared_ptr<Node> head;
    std::weak_ptr<Node> tail;
};
```

Avec cette version, chaque noeud n'est référencé qu'une seule fois :

```mermaid
flowchart LR
    head([head]) --> N1
    tail([tail]) --> N3

    subgraph Liste doublement chaînée
        N1["Nœud 1<br/><i>strong: 1, weak: 1</i>"] -->|next| N2["Nœud 2<br/><i>strong: 1, weak: 1</i>"]
        N2 -->|next| N3["Nœud 3<br/><i>strong: 1, weak: 1</i>"]

        N2 -.->|prev weak| N1
        N3 -.->|prev weak| N2
    end
```

et les nœuds seront correctement désalloués lorsque la liste sera détruite.
