Notes de cours complémentaires
==============================

Mise en place du TD
-------------------

Pour ce cours, nous aurons besoin de notions introduites dans le standard C++
2020. Il sera nécessaire de configurer les compilateurs et les éditeurs pour
les standards `c++20`, `c++23` ou `c++26`.

- `clang++ --std=c++20`
- `g++ --std=c++20`
- VSCode `Ctrl+Shift+P` `> C/C++ Edit Configuration (UI)` puis "C++ standard"

Par ailleurs, les messages d'erreurs sont souvent beaucoup plus aisément
compréhensible avec `clang++` qu'avec `g++`et ceci est particulièrement vrai
lorsqu'on manipule des templates.


Les contrats en C++
-------------------

La notion de contrat en C++ a été introduite pour résoudre des problèmes de
programmation avancée utilisant intensivement les templates. Nous n'irons pas
dans les raisons profondes qui justifient la présence des contrats, nous
essaieront plutôt de comprendre leur usage.

Prenons l'exemple d'une fonction qui calcule la somme des éléments d'un vecteur
d'entiers. ([contracts.cpp](exemples/contracts.cpp))

```c++
int sum(std::vector<int> vector) {
  int sum = 0;

  for (auto x : vector) {
    sum += x;
  }

  return sum;
}
```

Dans ce code, on utilise une syntaxe de la boucle `for` spécifique aux
objets *itérables* – comme des vecteurs.

On aimerait rendre cette fonction générique, c'est à dire utilisable avec
des vecteurs de n'importe quel type d'éléments. En voici une première version.

```c++
template <typename T>
T sum(std::vector<T> vector) {
  T sum = 0;

  for (auto x : vector) {
    sum = sum + x;
  }

  return sum;
}
```

La question qu'on veut maintenant se poser est : "à quelle condition ce
modèle de fonction peut être instancié sans erreur ?". Imaginons qu'on ait
la classe `Complex` suivante.

```c++
class Complex {
  private:
    double x, y;

  public:
    Complex(double x, double y) : x(x), y(y) {}
    Complex(int x) : x(x), y(0.0) {}

    friend std::ostream &operator <<(std::ostream &stream, Complex c);
};
```

Supposons également qu'on n'ait pas encore d'opérateur d'addition sur ces
nombres complexes. Par conséquent, l'instanciation de la fonction template `sum`
avec `Complex` va échouer. Si on écrit

```c++
std::vector<Complex> v { Complex(1.0, 0.0), Complex(0.0, 1.0) };
std::cout << "sum(v) = " << sum(v) << std::endl;
```

alors `clang++` va rapporter une erreur dans la fonction `sum`.

```
contracts.cpp:23:15: error: invalid operands to binary expression ('Complex' and 'Complex')
   23 |     sum = sum + x;
      |           ~~~ ^ ~
contracts.cpp:82:33: note: in instantiation of function template specialization 'sum2<Complex>' requested here
   82 |   std::cout << "sum2(v2) = " << sum2(v2) << std::endl;
      |       
```

La localisation de l'erreur émise est à l'intérieur de la fonction `sum`. Or,
la fonction `sum` est correcte, c'est bien l'appel à `sum` avec un type
qui n'implémente pas l'opérateur `+` qui est incorrect. C'est d'ailleurs
pour cette raison que `clang++` rajoute une note indiquant le lieu
de l'instanciation. Dans des codes plus compliqués, on peut avoir une
instanciation d'un template qui provoque l'instanciation d'un autre template
et ainsi de suite, de sorte qu'il peut être difficile de savoir quelle
est réellement l'instanciation fautive.

Par ailleurs, dans le cas d'une bibliothèque extérieure, le fait de relever
l'erreur dans le code de la bibliothèque plutôt qu'à l'endroit de
l'instanciation du template peut rendre le programmeur confus. Il va devoir
comprendre pourquoi son usage de la bibliothèque cause un problème dans
la bibliothèque.

Pour éviter ces problèmes, plusieurs techniques sont possibles comme l'usage de 
`static_assert` (C++11) ou les contrats (C++20). Nous allons voir comment
utiliser les seconds.

Les contrats sont une technique de programmation qui permettent de décrire
les conditions nécessaires pour qu'un template puisse être instancié. Le
contrat est passé entre le code appelant et le code appelé.

- Le code appelant doit donner des garanties sur les paramètres de template
  qu'il choisit.

- Le code appelé fournit en échange une fonction ou une classe pour ces
  paramètres de template.

Dans notre exemple, le contrat doit requérir que les types `T` puissent
être additionnés entre eux. On appelle cette clause du contrat un *concept*
et en voici une définition possible.

```c++
template <typename T>
concept summable = requires (T x, T y) {
  { x + y } -> std::convertible_to<T>;
};
```

Voici les éléments syntaxiques qui décrivent la définition du concept.

- `template <typename T>` indique que le concept s'applique à un type `T`.
- `requires (T x, T y) { ... }` indique que l'intérieur des accolades est une
  liste d'expressions utilisant deux varibles `x` et `y`, toutes les deux de
  type `t`.
- `{ x + y }` indique que l'expression `x + y` doit compiler sans erreur
- ` std::convertible_to<T>` indique que le résultat de l'expression doit
  pouvoir se convertir en `T`.

Toutes ces conditions sont nécessaires pour que la fonction `sum` puisse
être instanciée. S'il en manque une, l'instanciation échouera.

Nous pouvons ajouter cette contrainte à la fonction `sum`, en utilisant
le mot clé requires, suivi du concept et du type sur lequel il s'applique.

```c++
template <typename T>
T sum3(std::vector<T> vector) requires summable<T> {
  T sum(0);

  for (auto x : vector) {
    sum = sum + x;
  }

  return sum;
}
```

Désormais, `clang++` émettra une erreur au lieu de l'instanciation et en donnant
une chaîne d'explication compréhensible.

```
contracts.cpp:82:32: error: no matching function for call to 'sum'
   82 |   std::cout << "sum(v2) = " << sum(v2) << std::endl;
      |                                ^~~
contracts.cpp:38:3: note: candidate template ignored: constraints not satisfied [with T = Complex]
   38 | T sum3(std::vector<T> vector) requires summable<T> {
      |   ^
contracts.cpp:37:11: note: because 'Complex' does not satisfy 'summable'
   37 | template <summable T> requires summable<T>
      |           ^
contracts.cpp:33:7: note: because 'x + y' would be invalid: invalid operands to binary expression ('Complex' and 'Complex')
   33 |   { x + y } -> std::convertible_to<T>;
      |       ^
```

Pour que le contrat soit complet, il faudrait également ajouter une clause
qui indique que l'initialisation à zéro en début de la fonction `sum` est
possible.

```c++
template <typename T>
concept summable = requires (T x, T y) {
  { x + y } -> std::convertible_to<T>;
  { T(0) };
};
```


Concepts de la bibliothèque standard c++
----------------------------------------

Il existe de nombreux concepts déjà définis dans la bibliothèque standard,
qui se trouvent dans l'en-tête `<concept>`. Quelques exemples :

- `integral<T>` et `floating_point<T>` qui pourraient être utilisés pour
  résoudre les problème de génération de nombre aléatoire du TD3 ;
- `convertible_to<From, To>` qu'on a déjà utilisé ;
- `constructible_from<T, Args...>` qui aurait aussi pu être utilisé pour
  l'initialisation del a somme.


Syntaxe
-------

Les **contrats** peuvent être inséré grâce au mot clé `requires`. Il peut être
inséré après les arguments d'une fonction, ou après la déclaration
d'un template :


```c++
template <typename T> requires summable<T>
T sum3(std::vector<T> vector) requires summable<T> {
  ...
}
```

Il existe une syntaxe alternative plus concise, lorsqu'on veut contraindre
un argument de template avec un concept. Dans notre exemple, on peut remplacer
la déclaration `typename T` par `summable T`.

```c++
template <summable T>
T sum3(std::vector<T> vector) {
  ...
}
```

Cette syntaxe alternative permet de résumer

```c++
template <class T> requires some_concept<T, ...>
```

en 

```c++
template <some_concept<...> T>
```

y compris lorsque `some_concept` a plusieurs arguments de templates. Par
exemple, pour exprimer qu'un type `T` doit être convertible en `int` à l'aide
du concept `std::convertible_to<From,To>`, on écrira

```c++
template <std::convertible_to<int> T>
```

C'est cette syntaxe qui justifie le nom `convertible_to` qui se comprend quand
on n'a plus que le second argument à donner.

Un contrat peut être composé de plusieurs *contraintes* combinées avec les
opérateurs `&&` et `||`. Par exemple, le concept `summable` aurait pu être
défini ainsi :

```c++
#include <concepts>

template <typename T>
concept summable =
  std::constructible_from<T, int> &&
  requires (T x, T y) {
    { x + y } -> std::convertible_to<T>;
  };
```

Dans cet exemple, le concept `summable` est défini comme une conjonction
de deux contrainte, une contrainte définie par le concept
`std::constructible_from` instancié avec `T` et `int` et une *contrainte
atomique* sur l'addition.

Les contraintes atomiques sont ainsi définies parce qu'elles ne peuvent être
décomposées en conjonction ou disjonction d'autres contraintes.


Synthèse
--------

- Les **contrats** permettent de définir les règles qui doivent être respectées
  pour l'instanciation d'un template.
- Ils sont défini par une **contrainte** qui peut être une conjonction ou
  une disjonction de contraintes plus petites.
- Les **contraintes atomiques** définissent quelles opérations doivent être
  supportées par les arguments du template.
- Les **concepts** sont des noms données à des contraintes.


Confusion induite par le double usage de `requires`
---------------------------------------------------


Le mot clé `requires` a deux usage.

1. Il succède une déclaration template pour insérer un contrat et
2. il précède une contrainte atomique.

Donc si on souhaite définir un contrait qui consiste en une contrainte atomique,
il faut les deux usages de `requires`, l'un après l'autre.

```c++
template <typename T>
  requires requires (T x, T y) { { x + y } -> std::convertible_to<T>; }
T sum4(std::vector<T> vector) {
  T sum(0);

  for (auto x : vector) {
    sum = sum + x;
  }

  return sum;
}
```
