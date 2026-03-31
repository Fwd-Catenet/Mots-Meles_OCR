# aide pour l'utilisation du git
 
* chacun **doit** utiliser sa propre branche.
* **ne jamais modifier sur la branche master**

## modification de code en local

Lors ce qu'on veut modifier du code sur sa partie, il faut se mettre sur sa propre branche. Pour celà, utiliser la commande 
```
git checkout -b [nom de la branche]
```
**si la branche existe déjà** (on peut vérifier avec `git branch -v`), il suffit l'enlever l'option `-b` de la command checkout.

## push vers le remote

Pour push sur le remote gitlab, il faut s'assurer de push dans "la bonne direction" (`remote`). Pour cela, vérifier les remote associées au repertoire en local avec

```
git remote -v
```

Vérifier l'url vers laquelle on veut push (sur celle du cri ou sur gitlab.cri.epita.fr). Un nom est associé en face de l'url. Pour push vers cette dernière, utiliser :

```
git push [remote] [nom de votre branch]
```

### Merge vers la branche master

Sur gitlab, quand on push sur une branche, un message s'affiche en haut de la page du repo proposant de merge vers la branche master. Il suffit de suivre les étapes sans avoir à changer les options cochées (l'option "delete source branche" n'affecte pas votre code).

## Récupérer le code en ligne

Pour se mettre à jour, il suffit de sauvegarder son travail sur sa branch (commit) et le pull depuis le remote sur la branche master:
```
git add .
git commit -am "sauvegarde sur ma branche"
git checkout master
git pull [remote] master
```

et après, on peut mettre le tout sur la branche de travail personnelle :
```
git merge master [ma branche]
```


![pushandpull.png](pushandpull.png)