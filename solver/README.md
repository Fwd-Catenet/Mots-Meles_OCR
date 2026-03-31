# Solver S3 - L'abeille cool - promo 2028 - Martin


## Fonctionnement

Ceci est le solver de notre projet.
Pour voir comment ça fonctionne, voir [ici](documentation/howitworks.md).


## Utilisation

C'est très simple. Le solver prend deux paramètres :
* le nom du fichier où la matrice se trouve (voir [src/grid.txt](src/grid.txt))
* le nom qu'on cherche

### Appel

Le lancement du programe se fait par l'appel de la fonction `solver`. On lui donne le nom qu'on cherche dans l'argument `char* word` et le chemin pour acceder au fichier `char* filename`. On peut s'inspirer de la fonction `run` qui est juste la fonction main mais renommée.

### Résultat

Le résultat est une liste (initialisée avec `malloc`) de 4 entier. `int* res = malloc(4 * sizeof(int))`

* Si le mot est trouvé : Les deux premiers indices sont les coordonées du point de départ et les deux derniers sont les coordonées du point d'arrivée.
* Si le mot n'est pas trouvée : tous les indices sont à `-1`;

**/!\ ATTENTION** : il faut bien penser à *`free`* le résultat qu'on a trouvé !!