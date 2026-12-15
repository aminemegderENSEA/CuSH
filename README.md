# CuSH — Custom Shell

**TP de programmation système — ENSEA**  
**Binôme :** Mohamed Al Amine MEGDER et Abdelmoughit HAJJI LAAMOURI  
**Dépôt GitHub :** <https://github.com/aminemegderENSEA/CuSH>

## 1. Présentation

CuSH (*Custom Shell*) est un interpréteur de commandes simplifié développé en langage C dans le cadre du TP de programmation système de l'ENSEA.

Le programme lit les commandes saisies par l'utilisateur, crée un processus fils pour les exécuter et affiche des informations sur leur terminaison. Il prend également en charge les arguments et les redirections simples de l'entrée et de la sortie standard.

## 2. Fonctionnalités réalisées

Les fonctionnalités des questions 1 à 7 sont intégrées dans la version principale du programme.

### Q1 — Message d'accueil et invite de commande

Au démarrage, CuSH affiche un message d'accueil, une indication pour quitter le shell et une invite de commande :

```text
Welcome to Custom Shell!
Pour quitter, tapez 'exit'.
CuSH %
```

Les appels `write()` et `read()` sont utilisés pour les échanges avec le terminal.

### Q2 — Exécution des commandes

CuSH lance les commandes externes à l'aide des mécanismes de création et d'exécution de processus :

- `fork()` crée un processus fils ;
- `execvp()` remplace le processus fils par la commande demandée ;
- `waitpid()` permet au processus parent d'attendre la fin du fils et de récupérer son statut.

Le processus parent reste actif et affiche une nouvelle invite après l'exécution.

### Q3 — Fermeture du shell

Deux méthodes permettent de quitter CuSH :

- la commande intégrée `exit` ;
- la fin de l'entrée standard (EOF), notamment avec `Ctrl+D` dans un terminal.

Le shell affiche alors un message d'au revoir avant de se terminer.

### Q4 — Statut de terminaison de la commande

Après l'exécution d'une commande, le statut du processus fils est analysé à l'aide des macros de `<sys/wait.h>` :

- `WIFEXITED()` et `WEXITSTATUS()` pour une terminaison normale et son code de retour ;
- `WIFSIGNALED()` et `WTERMSIG()` pour une terminaison provoquée par un signal et le numéro de ce signal.

Le prompt affiche le résultat de la commande précédente, par exemple :

```text
CuSH [exit:0|...ms] %
CuSH [exit:1|...ms] %
CuSH [sign:...|...ms] %
```

### Q5 — Mesure du temps d'exécution

Le temps écoulé est mesuré avec `clock_gettime()` et l'horloge `CLOCK_MONOTONIC`.

La mesure commence avant la création du processus fils et se termine lorsque `waitpid()` indique que celui-ci a terminé. La durée est convertie en millisecondes et affichée dans le prompt avec le statut de la commande.

### Q6 — Gestion des arguments

La ligne de commande est découpée en mots à l'aide de `strtok()`. Les éléments sont ensuite placés dans le tableau `argv[]`, terminé par un pointeur `NULL`, puis transmis à `execvp()`.

La version actuelle prévoit un maximum de 63 arguments pour une commande.

**Remarque sur les versions intermédiaires :** dans le dossier `questions/` de l'archive, les fichiers `Q5.c` et `Q6.c` sont identiques. La gestion des arguments est néanmoins présente dans la version consolidée du shell.

### Q7 — Redirections de l'entrée et de la sortie standard

CuSH reconnaît les opérateurs de redirection suivants :

- `<` redirige l'entrée standard depuis un fichier ;
- `>` redirige la sortie standard vers un fichier. Le fichier est créé s'il n'existe pas et son contenu est remplacé s'il existe déjà.

Les redirections sont préparées dans le processus fils avec `open()`, `dup2()` et `close()`, avant l'appel à `execvp()`.

Exemples d'utilisation :

```text
CuSH % cat < input.txt
CuSH % echo Bonjour > output.txt
CuSH % cat < input.txt > copie.txt
```

Les opérateurs `<` et `>` doivent être séparés des autres éléments par des espaces ou des tabulations, car la ligne est découpée à partir de ces séparateurs.

## 3. Organisation du projet

```text
CuSH/
├── code/
│   ├── inc/
│   │   └── fct.h
│   └── src/
│       ├── fct.c
│       └── main.c
├── questions/
│   ├── Q1.c
│   ├── Q2.c
│   ├── Q3.c
│   ├── Q4.c
│   ├── Q5.c
│   ├── Q6.c
│   └── Q7.c
├── .gitignore
└── README.md
```

- `code/src/main.c` contient la boucle principale du shell et la gestion des commandes.
- `code/src/fct.c` regroupe les fonctions utilitaires : affichage, lecture d'une ligne et mesure du temps.
- `code/inc/fct.h` contient les constantes, les codes de retour et les prototypes partagés.
- `questions/` conserve les fichiers sources correspondant aux étapes successives du TP. Des exécutables associés à ces étapes sont également présents dans le dépôt.

## 4. Compilation et exécution

Depuis la racine du dépôt, compiler la version consolidée avec GCC :

```bash
gcc -Wall -Wextra -Werror -std=c11 -D_POSIX_C_SOURCE=200809L \
    -Icode/inc code/src/main.c code/src/fct.c -o CuSH
```

Puis lancer le shell :

```bash
./CuSH
```

L'option `-D_POSIX_C_SOURCE=200809L` permet notamment de rendre disponible la déclaration de `clock_gettime()` lors d'une compilation en mode C11 sur les systèmes Linux compatibles.

## 5. Vérifications réalisées

Les vérifications suivantes ont été effectuées sur la version consolidée :

| Vérification | Comportement observé |
|---|---|
| Compilation avec `-Wall -Wextra -Werror` | Compilation sans avertissement ni erreur avec la commande ci-dessus |
| Commande avec arguments (`echo hello world`) | Les arguments sont transmis à la commande |
| Commandes `true` et `false` | Les codes de retour `0` et `1` apparaissent dans le prompt |
| Commande inexistante | Le shell affiche une erreur et récupère le code `127` |
| Redirection `>` | La sortie de la commande est écrite dans le fichier indiqué |
| Redirection `<` | La commande lit le contenu du fichier indiqué |
| Fin de l'entrée standard | Le shell affiche le message d'au revoir et se termine |
| Ligne trop longue | Le shell signale que la ligne dépasse la taille maximale prévue |

Le code prévoit également l'affichage du numéro d'un signal lorsqu'une commande se termine de cette manière.

## 6. Limites de la version actuelle

La réalisation s'arrête à la question 7 du TP. Les fonctionnalités suivantes n'ont pas été implémentées :

- **Q8 :** communication entre commandes à l'aide de pipes (`|`) ;
- **Q9 :** exécution des commandes en arrière-plan (`&`) et gestion associée des processus.

Le découpage des commandes est volontairement simple : les arguments sont séparés par des espaces ou des tabulations. Les guillemets et les arguments contenant des espaces ne sont pas interprétés comme dans un shell complet. Les redirections doivent donc être écrites sous la forme illustrée dans la section Q7.

## 7. Conclusion

Ce projet a permis de mettre en pratique plusieurs mécanismes fondamentaux de la programmation système sous Linux : gestion des processus avec `fork()` et `execvp()`, synchronisation avec `waitpid()`, manipulation des descripteurs de fichiers avec `open()` et `dup2()`, ainsi que mesure du temps avec `clock_gettime()`.

La version actuelle de CuSH regroupe les fonctionnalités développées jusqu'à la question 7. Les pipes et l'exécution en arrière-plan constituent les prolongements qui resteraient à réaliser pour couvrir l'intégralité du TP.
