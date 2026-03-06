# Difficultes

Rapport sur les difficultes rencontrés un peu partout

## Décorateurs

Les décorateurs semblaient être une bonne idée mais nous avions un problème, la construction même du décorateur empêche l'héritage, nous ne pouvions plus override la méthode draw de la bestiole. Il était en soi possible de passer en paramètre un pointeur vers le milieu au gadget, lui permettant d'avoir une méthode draw et d'écrire sur la même interface mais il fallait aussi récupérer les informations de la bestiole pour pouvoir lui apporter les modification nécessaire à l'affichage des capteurs. La solution des décorateurs finissait peu à peu à être de plus en plus à se complexifier et donc nous avons choisi de partir sur une méthode plus simple et plus claire pour l'implémentation des gadgets soit une liste de gadgets que chaque bestiole possède.
