# CuSH — ENSEA in the Shell

**TP de programmation système (Custom Shell) — ENSEA**    
**Binôme :** Mohamed Al Amine MEGDER / Abdelmoughit HAJJI LAAMOURI  

---

## 1. Présentation du projet

Ce projet consiste à développer un interpréteur de commandes simplifié (*shell*) en langage C, dans le cadre du TP de programmation système « ENSEA in the Shell ».

L'objectif est de réaliser progressivement un micro-shell capable de lire et d'exécuter des commandes, de gérer sa propre fermeture et d'afficher des informations relatives à l'exécution des programmes.

Le développement est organisé en plusieurs étapes, chacune correspondant à une fonctionnalité demandée dans le sujet du TP.

## 2. Environnement de développement

- **Langage :** C
- **Système d'exploitation :** Linux
- **Compilateur :** GCC
- **Gestion de versions :** Git
- **Hébergement du projet :** GitHub
- **Dépôt :** https://github.com/aminemegderENSEA/CuSH

## 3. Fonctionnalités réalisées

### Question 1 — Message d'accueil et prompt

La première étape consiste à afficher un message d'accueil lorsque le shell est lancé, suivi d'un prompt permettant à l'utilisateur de savoir qu'il peut saisir une commande.

Les fonctions `write()` et `read()` sont utilisées pour communiquer avec le terminal.

Le shell affiche notamment :

```text
Welcome to Custom Shell!
Pour quitter, tapez 'exit'.
CuSH %
```

Cette première étape met en place l'interface d'interaction avec l'utilisateur.

### Question 2 — Lecture et exécution des commandes

La deuxième étape ajoute la possibilité de saisir et d'exécuter des commandes simples, sans arguments complexes.

Le fonctionnement repose sur les mécanismes suivants :

- `read()` permet de récupérer la commande saisie par l'utilisateur.
- `fork()` crée un processus fils chargé de l'exécution.
- `execvp()` remplace le processus fils par le programme demandé.
- `wait()` permet au processus parent d'attendre la fin du processus fils.

La commande est également découpée en arguments à l'aide de `strtok()`, afin de préparer sa transmission à `execvp()`.

Le processus parent conserve ainsi le contrôle du shell et peut afficher de nouveau le prompt après l'exécution.

### Question 3 — Gestion de la sortie du shell

La troisième étape permet de quitter proprement le shell de deux manières :

**1. Avec la commande `exit`**

Lorsque l'utilisateur saisit `exit`, le shell affiche un message d'au revoir puis termine son exécution.

**2. Avec `Ctrl+D`**

Le caractère EOF (*End Of File*) est détecté lorsque `read()` renvoie `0`.

Le shell affiche alors un message d'au revoir et se termine.

Cette fonctionnalité permet de gérer correctement les deux principales méthodes de fermeture demandées dans le sujet.

### Question 4 — Affichage du code de retour ou du signal

La quatrième étape consiste à afficher dans le prompt les informations concernant la terminaison de la commande précédente.

Le processus parent récupère le statut du processus fils grâce à `wait()` ou `waitpid()`.

Les macros de `<sys/wait.h>` permettent ensuite d'interpréter ce statut :

- `WIFEXITED(status)` vérifie si le processus s'est terminé normalement.
- `WEXITSTATUS(status)` récupère son code de retour.
- `WIFSIGNALED(status)` vérifie si le processus s'est terminé à cause d'un signal.
- `WTERMSIG(status)` récupère le numéro du signal responsable de sa terminaison.

Le prompt est alors adapté au résultat de la commande précédente.

Exemples :

```text
CuSH % true
CuSH [exit:0] %

CuSH % false
CuSH [exit:1] %

CuSH % unknowncommand
CuSH [exit:127] %
```

En cas de terminaison par signal, le prompt prend la forme :

```text
CuSH [sign:N] %
```

où `N` représente le numéro du signal.

Cette fonctionnalité permet à l'utilisateur de connaître immédiatement le résultat de la dernière commande exécutée.

## 4. Compilation et exécution

Les fichiers peuvent être compilés individuellement avec GCC.

Exemple pour la quatrième question :

```bash
gcc -Wall -Wextra -Werror -std=c11 Q4.c -o CuSH_Q4
```

Puis lancer le programme :

```bash
./CuSH_Q4
```

Les options de compilation permettent notamment d'activer les avertissements et de traiter ceux-ci comme des erreurs.

## 5. Tests effectués

Les tests suivants ont été utilisés pour vérifier les fonctionnalités développées :

| Test | Résultat attendu |
|---|---|
| Lancement du shell | Affichage du message d'accueil et du prompt |
| Exécution de `true` | Code de retour `0` |
| Exécution de `false` | Code de retour `1` |
| Commande inexistante | Code de retour `127` |
| Saisie de `exit` | Fermeture du shell |
| Saisie de `Ctrl+D` | Fermeture du shell |
| Terminaison par signal | Affichage du numéro du signal |

Les tests d'exécution des commandes et de gestion de leur statut ont été effectués durant le développement.

## 6. Organisation du développement avec Git

Le projet est hébergé sur GitHub et géré avec Git.

Les modifications sont enregistrées progressivement afin de conserver un historique du développement et de pouvoir retrouver les différentes étapes de réalisation.

Le dépôt est accessible à l'adresse suivante :

https://github.com/aminemegderENSEA/CuSH

## 7. Conclusion et perspectives

Les quatre premières questions ont permis de mettre en place les fonctionnalités fondamentales du micro-shell CuSH.

Le projet utilise notamment les appels système et mécanismes de gestion des processus suivants :

- `read()` et `write()` pour les entrées et sorties ;
- `fork()` et `execvp()` pour la création et l'exécution des processus ;
- `wait()` et `waitpid()` pour la synchronisation avec les processus fils ;
- les macros de `<sys/wait.h>` pour interpréter leur statut de terminaison.

Les prochaines étapes du TP consisteront à ajouter la mesure du temps d'exécution, la gestion des commandes avec arguments, les redirections, les pipes et l'exécution des processus en arrière-plan.

