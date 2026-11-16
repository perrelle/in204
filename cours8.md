Notes de cours complémentaires
==============================

Introduction
------------

Revenons à l'exemple du cours 2 : une bibliothèque de formes géométriques. Pour
rester simple, supposons qu'on ait deux formes, les cercles et les carrés, et
que ces classes implémentent une méthode `area` qui retourne l'aire de la figure
([polymorphic-shapes1.cpp](exemples/polymorphic-shapes1.cpp)).

```mermaid
flowchart TD
    Circle --> Shape
    Square --> Shape
```

```c++
struct Point {
  double x, y;
};

class Shape {
  Point center;

public:
  Shape(Point center) : center(center) {}

  double area() const {
    throw new runtime_error("Shape::area() not implemented");
  }
};

class Square : public Shape {
  double side;

public:
  Square(Point center, double side) : Shape(center), side(side) {}

  double area() const {
    return side * side;
  }
};

class Circle : public Shape {
  double radius;

public:
  Circle(Point center, double radius) : Shape(center), radius(radius) {}

  double area() const {
    const float pi = 3.14159265f;
    return pi * radius * radius;
  }
};
```

La classe de base `Shape` n'a pas d'implémentation de `area` et se contente
de lever une exception si elle est appelée (Cf. cours précédent).

On cherche maintenant à manipuler une collection de formes, en utilisant  un
vecteur par exemple.

```c++
  // Build an heterogeneous vector of shapes 
  std::vector<Shape*> shapes{
    new Square({1,1}, 2),
    new Circle({3,3}, 1),
    new Square({3,1}, 1)
  };
```

Que peut-on faire avec un tel vecteur ? Peut-on, par exemple, calculer la somme
des aires des figures qu'il contient ?

```c++
  double total_area = 0.0;
  for (Shape* s : shapes) {
    total_area += s->area();
  }
```

Si on exécute ce code, on se rend compte qu'une exception `std::runtime_error`
est levée, correspondant à l'exception levée par la fonction `Shape::area`.

La logique est la suivante.

1. On appelle `area` à travers un pointeur : `s->area()`.
2. Ce pointeur est de type `Shape*`.
3. Le compilateur va donc chercher la méthode `Shape::area`.

Or ce n'est pas la logique que l'on souhaite. On aimerait que le compilateur
choisisse la méthode à appeler, pas **selon le type du pointeur qui sert à
identifier l'objet** mais **selon le type réel de l'objet vers lequel il pointe**.

Pour obtenir ce comportement, il faut déclarer la méthode `area` comme
*virtuelle*. Lorsqu'une méthode est virtuelle, le compilateur choisit la
méthode en fonction du type **dynamique** de l'objet et non en fonction du type
**statique** du pointeur à travers lequel on y accède.

Dans notre exemple, le pointeur `s` est toujours de type `Shape*`. Il ne change
pas, il est statique. Par contre, il pointe successivement sur des objets de
type `Shape`, `Circle` puis `Shape` à nouveau : le type de l'objet vers lequel
il pointe change, il est dynamique.

Pour déclarer une méthode virtuelle, on ajoute le mot clé *virtual* devant la
déclaration de la méthode. Il n'est nécessaire de le faire que dans la classe de
base ([polymorphic-shapes2.cpp](exemples/polymorphic-shapes2.cpp)).

```c++
class Shape {
  Point center;

public:
  Shape(Point center) : center(center) {}

  virtual double area() const = 0;
};

class Square : public Shape {
  double side;

public:
  Square(Point center, double side) : Shape(center), side(side) {}

  double area() const override {
    return side * side;
  }
};

class Circle : public Shape {
  double radius;

public:
  Circle(Point center, double radius) : Shape(center), radius(radius) {}

  double area() const override {
    const float pi = 3.14159265f;
    return pi * radius * radius;
  }
};
```

Avec cette modification, le calcul de la somme des aires est maintenant
fonctionnel : à chaque appel de `s->area()` c'est la bonne méthode
`Square::Area` ou `Circle::Area` qui est appelée.


Méthodes virtuelles pures
-------------------------

Notez la présence du `= 0` après la déclaration dans la classe `Shape` :

```c++
virtual double area() const = 0;
```

Il sert à rendre explicite le fait que cette méthode n'a pas d'implantation
dans la classe de base. On dit qu'il s'agit d'une méthode *virtuelle pure*.
Une classe qui possède une méthode virtuelle pure est appelée *classe
abstraite*.

Il est interdit d'instancier une classe abstraite, le compilateur émettra une
erreur si on essaie.

```
polymorphic-shapes2.cpp:46:9: error: allocating an object of abstract class type 'Shape'
   46 |     new Shape({1,1})
      |         ^
polymorphic-shapes2.cpp:14:18: note: unimplemented pure virtual method 'area' in 'Shape'
   14 |   virtual double area() const = 0;
      |  
```

Les classes dérivées qui ne définissent pas une méthode virtuelle sont
elles-mêmes pures et ne pourront pas non plus être instanciées.


Le mot clé `override`
---------------------

Le mot clé `override` permet au programmeur de demander au compilateur de
vérifier que la méthode est bien une redéfinition d'une méthode virtuelle. Il
permet d'éviter de la confusion lorsqu'on a fait une erreur dans le prototype
de la fonction.


Autre exemple d'application : les gestionnaires d'évènements
------------------------------------------------------------

En C, il est fréquent d'avoir recourt à des fonctions `callback` : des pointeurs
de fonction qu'on donne dans le but qu'elles soient appelées en retour, plus
tard, lors de la fin d'une tâche ou la survenue d'un évènement. On peut
implémenter la même chose avec des méthodes virtuelles.

Par exemple, un gestionnaire d'évènement interceptant des clics de souris
pourrait être défini comme une classe dérivée de la classe qui suit.

```c++
class EventHandler {
public:
  virtual void onClick() = 0;
};
```


Dans les autres langages
------------------------

- En python, tous les appels sont résolus à l'exécution, toutes les méthodes
  sont virtuelles.
- En Java, les méthodes sont virtuelles par défaut. Le mot clé `abstract` permet
  de définir des méthodes virtuelles pures ou des classes abstraites.
- En C#, la logique est similaire à celle du C++.


Disposition en mémoire
----------------------

Il est possible d'avoir une idée de la disposition en mémoire d'un objet en
affichant les adresse de ses différents champs
([layout.cpp](exemples/layout.cpp)).

Le résultat de l'exécution va varier d'un compilateur à l'autre et d'une
exécution à l'autre.

```c++
#include <iostream>

class C {
public:
    virtual void f() {}

    int x;
    int y;
    int z;
};

int main() {
    C c;

    std::cout
        << "&c = " << &c << std::endl
        << "&c.x = " << &c.x << std::endl
        << "&c.y = " << &c.y << std::endl
        << "&c.z = " << &c.z << std::endl;

    return 0;
}
```

En regardant attentivement les adresses affichées, on peut voir qu'il y a
un espace réservée, généralement entre l'adresse de début de l'objet et
l'adresse du premier champ. Cet espace est assez grand pour stocker un pointeur
vers une table des méthodes.

Une *table des méthodes* est un tableau des pointeurs de fonctions qui contient
les adresses des méthodes virtuelles. Ainsi, il suffit, à l'exécution, d'aller
chercher la bonne fonction dans cette table.
