Notes de cours complémentaires
==============================

Fonctions lambda
----------------

Le terme "fonction lambda" fait référence au [lambda calcul](https://fr.wikipedia.org/wiki/Lambda-calcul), un modèle de calcul
mathématique. En C++, il s'agit d'une syntaxe permettant de crée et référencer
une fonction à un endroit où on attend une expression.

Par exemple, la fonction `std::for_each_n` permet d'appliquer une fonction
sur `n` éléments à partir d'un itérateur. Il attend une fonction
en paramètre. Aussi, au lieu d'écrire

```c++
#include <vector>
#include <algorithm>

void print_int(int x) {
  std::cout << x << std::endl;
}

int main() {
  std::vector<int> v{ 42, 17, 31 };
  std::for_each_n(v.begin(), 3, print_int);
}
```

il est plus commode d'écrire

```c++
int main() {
  std::vector<int> v{ 42, 17, 31 };
  std::for_each_n(v.begin(), 3, [] (int x) {
    std::cout << x << std::endl;
  });
}
```

Cette syntaxe sera utile pour définir des tâches à invoquer avec `std::thread`
ou `std::async`.

La syntaxe d'une fonction lambda est la suivante.

```c++
[capture] (arguments) { corps }
```

Par exemple, pour définir une fonction qui pour chaque entier retourne son
successeur, on peut écrire

```c++
auto f = [] (int x) { return x + 1; };
```

S'il n'y a aucun argument, on peut omettre les parenthèses.

```c++
auto f2 = [] { return 42; };
```

Si la fonction doit faire référence à des variables locales, on doit mettre
ces variables entre les crochets pour qu'elle soient capturées.

```c++
int y = 42;
auto g = [y] (int x) { return x + y; };
```

Il s'agit d'une copie de la variable y. Si on veut éviter de copier les
variables capturées, ou si on veut que les modification sur cette variable
impacte l'environnement, on peut à les capturer par référence.

```c++
std::vector<int> v{ 42, 17, 31 };
auto h = [&v] (int x) { v.push_back(x); };
```

Ainsi, dans cet exemple, `v` sera modifié par les appels de `h`. Attention : si
la fonction `h` est appelée alors que `v` n'existe plus (parce qu'on est sorti
de la fonction), le programme sera incorrect et risque d'être interrompu.

