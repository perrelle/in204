Notes de cours complémentaires
==============================

Introduction
------------

La gestion des erreurs est un problème courant lorsqu'on programme. Si elle
est mal faite, l'utilisateur ne comprendra pas les échecs du programme.
Cependant, établir une bonne gestion des erreurs peut être fastidieux.

En C, la gestion des erreurs est un des rares usages considérés comme légitimes
de l'instruction `goto` pourtant très décriée. Voici un exemple de lecture de
fichier, comme on pourrait l'écrire en C
([error-handling.c](exemples/error-handling.c)).

```c
int read_file(char const *filename) {
  char const* error;

  // Open to open the file in binary mode
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    error = strerror(errno);
    goto error_handling;
  }

  // Read the 4-byte magic number
  uint32_t magic = 0;
  if (fread(&magic, sizeof(uint32_t), 1, file) != 1) {
    if (feof(file))
      error = "File is too short";
    else
      error = "Failed reading the magic number";
    goto error_handling;
  }

  // Validate the magic number
  if (magic != 0x4947414D) {
    error = "Invalid file format";
    goto error_handling;
  }

  // Read the rest of the file payload
  char buffer[BUFFER_SIZE];
  size_t bytesRead = 0;
  while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
    fwrite(buffer, 1, bytesRead, stdout); // Print the payload to stdout
    if (ferror(file)) {
      error = "An error occurred while reading";
      goto error_handling;
    }
  }

  fclose(file);
  return 0;

error_handling:
  fprintf(stderr, "Cannot read file '%s': '%s'.\n", filename, error);
  if (file != NULL)
    fclose(file);
  return 1;
}
```

Chaque fois qu'une erreur est rencontrée, la cause de l'erreur est stockée
dans une chaîne `error` et l'instruction `goto` envoie au label `error_handling`
après lequel est regroupé la gestion des erreurs.

Sans `goto`, la gestion est un peu plus difficile : il faut souvent écrire une
*cascade* de `if`-`then`-`else` et risquer d'oublier des cas d'erreur, ou bien
dupliquer tout ou une partie de la gestion des erreurs.

En C++ et dans d'autres langages, on peut utiliser un autre mécanisme pour
la gestion des erreurs : les *exceptions* dont voici la syntaxe.

```c++
try {
    ...
    if (error) {
        throw my_exception;
    }
} 
catch (TypeException const& e) {
    ...
} 
```

L'instruction `throw` permet de *lever* une exception qui interrompt le flot
d'exécution, comme le ferait un `return` ou un `goto`. Si cette exception est
levée à l'intérieur d'un bloc `try`, elle peut être rattrapée dans le bloc
`catch` suivant.

Voici comment on peut réécrire le programme précédent en C++ ([error-handling.cpp](exemples/error-handling.cpp)).

```c++
void read_file(const std::string filename) {
  // Open to open the file in binary mode
  std::ifstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open file.");
  }

  // Read the 4-byte magic number
  uint32_t magic = 0;
  file.read(reinterpret_cast<char*>(&magic), sizeof(uint32_t));
  if (file.gcount() != sizeof(uint32_t)) {
    if (file.eof()) {
      throw std::runtime_error("File is too short.");
    } else {
      throw std::runtime_error("Failed reading the magic number.");
    }
  }

  // Validate the magic number
  if (magic != 0x4947414D) {
    throw std::runtime_error("Invalid file format.");
  }

  // Read the rest of the file payload
  char buffer[BUFFER_SIZE];
  while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
    if (file.bad()) {
      throw std::runtime_error("An error occurred while reading.");
    }

    std::cout.write(buffer, file.gcount()); // Print the payload to stdout
  }
}

int main() {
  std::string filename = "data.bin";
  try {
    read_file(filename);
    return 0;
  }
  catch (const std::exception& e) {
    std::cerr
      << "Cannot read file '" << filename << "': "
      << e.what() << std::endl;
    return 1;
  }
}
```

Cet exemple utilise l'instruction `throw` pour lever des exceptions de type
`runtime_error` (définies dans la bibliothèque standard) rattrapées par la
fonciton `main`.

La version C++ a deux avantages par rapport à la version C.

1. Il évite l'usage des `goto` et des cascades de `if` qui sont propices aux
   erreurs. Le premier parce qu'il y a un risque de sauter "par dessus"
   l'initialisation de variables, le second par ce qu'il nuit à la lisibilité
   du code.
2. Grâce aux destructeurs des objets (cours 1), on est sûrs de ne jamais oublier
   de libérer des ressources. Quelle que soit la manière dont on sort de la
   fonction `read_file` - par `return` ou par `throw`, le destructeur de `file` 
   est appelé et il ferme le fichier.
3. La gestion de l'erreur peut être déplacée au delà de la fonction dans
   laquelle elle apparaît, tandis que les `goto` n'ont pas le droit de sortir
   d'une fonction.

Nous voyons dans cet exemple que le `throw` ne doit pas forcément être
directement dans le bloc `try` : il peut apparaître dans une fonction appelée
dans le bloc `try`. Le nombre d'appel de fonctions avant de tomber sur
l'instruction `throw` n'a pas d'importance. La seule chose qui compte c'est
qu'on soit entré dans le bloc `try` et qu'on n'en soit pas encore sorti.

L'exemple peut être simplifié si on laisse la bibliothèque standard lever
directement des exceptions lorsqu'une opération sur les fichiers échoue.
Pour cela, il faut appeler la méthode `exceptions` sur le flux concerné, ici
`file`. Cette fonctionnalité simplifie radicalement l'exemple
([error-handling2.cpp](exemples/error-handling2.cpp)).

```c
void read_file(const std::string filename) {
  std::ifstream file;

  // Set fil to throw exceptions on failures
  file.exceptions(std::ios::failbit | std::ios::badbit);

  // Open to open the file in binary mode
  file.open(filename, std::ios::binary);

  // Read the 4-byte magic number
  uint32_t magic = 0;
  file.read(reinterpret_cast<char*>(&magic), sizeof(uint32_t));

  // Validate the magic number
  if (magic != 0x4947414D) {
    throw std::runtime_error("Invalid file format.");
  }

  // Read the rest of the file payload
  char buffer[BUFFER_SIZE];
  file.exceptions(std::ios::badbit); // Disable 'EOF' exceptions
  while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
    std::cout.write(buffer, file.gcount()); // Print the payload to stdout
  }
}
```


Autre exemple : l'allocation mémoire
------------------------------------

Par défault, les opérateurs `new` et `new []` lèvent une exception
`std::bad_alloc`quand il est possible d'allouer de la mémoire. Un programme peut
rattraper cette exception pour éviter un crash du programme et tenter de
continuer son exécution malgré tout ([error-handling3.cpp](exemples/error-handling3.cpp)).

```c
int main() {
  try {
    unsigned long long size = 10000000000ULL; 
    int* array = new int[size];

    std::cout << "Allocation successful" << std::endl;

    delete [] array;
  } catch (std::bad_alloc const& e) {
    std::cerr << "Allocation failed: " << e.what() << std::endl;
  }
}
```


Dans les autres langages
------------------------

Le mécanisme d'exceptions a été intégré dans de nombreux langages populaires.

- en Java et en C# avec `throw`, `try ... catch ... finally` et la distinction
  entre les exceptions, prévues pour être rattrapées, et les erreurs à
  l'exécution pointant vers des erreurs de programmation dont on aimerait
  qu'elles ne se produisent jamais ;
- en Python avec `throw`, `try ... except ... else ... finally` ;
- en OCaml avec `raise` et `try ... with`.

D'autres langages ont choisi de ne pas intégrer les exceptions comme Rust, qui
préfère intégrer la notion d'erreur dans les types retournés par les fonctions
et forcer ainsi le programmeur à toujours gérer les cas d'erreur.


Le type des exceptions
----------------------

Une exception peut être n'importe quel type, comme un type standard `int` ou
`char const*` :

```c++
throw 42;
throw "Message d'erreur"
```

On préférera néanmoins utiliser des objets, et définir des classes d'exceptions.
La bibliothèque standard c++ définit déjà des classes d'exception qui peuvent
être réutilisées dans `<stdexcept>`.

```mermaid
flowchart LR
    std::exception["std::exception"]:::root

    std::exception --> logic_error["std::logic_error"]
    std::exception --> runtime_error["std::runtime_error"]
    std::exception --> bad_typeid["std::bad_typeid"]
    std::exception --> bad_cast["std::bad_cast"]
    std::exception --> bad_weak_ptr["std::bad_weak_ptr (C++11)"]:::cpp11
    std::exception --> bad_function_call["std::bad_function_call (C++11)"]:::cpp11
    std::exception --> bad_alloc["std::bad_alloc"]
    std::exception --> bad_exception["std::bad_exception"]
    std::exception --> ios_legacy["std::ios_base::failure (Avant C++11)"]:::legacy

    logic_error --> invalid_argument["std::invalid_argument"]
    logic_error --> domain_error["std::domain_error"]
    logic_error --> length_error["std::length_error"]
    logic_error --> out_of_range["std::out_of_range"]
    logic_error --> future_error["std::future_error (C++11)"]:::cpp11
    logic_error --> format_error["std::format_error (C++20)"]:::cpp20
    logic_error --> nonexistent["std::nonexistent_local_time (C++20)"]:::cpp20
    logic_error --> ambiguous["std::ambiguous_local_time (C++20)"]:::cpp20

    runtime_error --> range_error["std::range_error"]
    runtime_error --> overflow_error["std::overflow_error"]
    runtime_error --> underflow_error["std::underflow_error"]
    runtime_error --> system_error["std::system_error (C++11)"]:::cpp11

    system_error --> ios_modern["std::ios_base::failure (Depuis C++11)"]:::cpp11
    system_error --> filesystem_error["std::filesystem::filesystem_error (C++17)"]:::cpp17

    bad_alloc --> bad_array_new_length["std::bad_array_new_length (C++11)"]:::cpp11
```

Définir une classe d'exception permet d'embarquer de l'information
supplémentaire à propos de l'erreur qui permettra ou d'adapter la réponse,
ou d'afficher plus d'information à l'utilisateur ou dans un fichier journal.

Avoir plusieurs classes d'exception permet aussi de filtrer la gestion d'erreur
en fonction du type d'exception. On peut avoir plusieurs bloc catch, chacun
spécialisé dans un type d'exception.

```c++
try {
  ...
}
catch (type_exception1 e) {
  ...
}
catch (type_exception2 e) {
  ...
}
catch (type_exception3 e) {
  ...
}
```

Si aucun bloc catch ne correspond au type de l'erreur, alors l'exception fait
sauter l'exécution du programme jusqu'au bloc catch suivant. S'il n'y en a pas,
l'exécution du programme s'arrête complètement. On veut généralement éviter
cette situation, parce qu'elle prive l'utilisateur d'un message compréhensible.


Relancer des exceptions
-----------------------

Quand un gestionnaire d'exception ne peut pas complètement gérer l'exception, il
peut la relancer pour qu'elle soit capturée par le gestionnaire d'exception
suivant.

```c++
try {
  char buffer[BUFFER_SIZE];
  file.read(buffer, sizeof(buffer));
}
catch (std::ios_base::failure const& e) {
  if (file.eof()) // File end reached, everything is fine
    return;
  else
    throw; // Otherwise re-throw the exception
}
```
