📌 Description

L’objectif est de recréer un shell minimaliste en C, capable d’interpréter et d’exécuter des commandes comme le ferait Bash.

Ce projet a été réalisé en travail de groupe de deux.



👩‍💻 Ma contribution

Dans ce projet, j’ai eu un rôle central dans la mise en place et l’architecture globale.
J’ai notamment pris en charge :


🔧 Mise en place du projet

Création et organisation de l’architecture du projet

Écriture et configuration du Makefile

Initialisation de la structure globale du programme

Mise en place initiale du garbage collector

🔎 Parsing

Implémentation complète du parsing

Tokenisation

Gestion des quotes

Gestion des redirections

Structuration des commandes pour l’exécution


💬 Builtins

Implémentation des builtins suivants :

cd

echo

exit

pwd


🔄 Expansions

Gestion des variables d’environnement

Expansion du $?

Intégration des expansions dans le flux de parsing


🚦 Signaux

Gestion des signaux (Ctrl+C, Ctrl+D, etc.)

Comportement cohérent avec Bash dans les différents contextes (prompt, exécution, heredoc…)


🛠️ Compétences développées

Programmation système en C

Gestion des processus (fork, execve, pipe)

Gestion des signaux

Manipulation avancée de la mémoire

Conception d’architecture logicielle

Travail en équipe sur un projet complexe


🚀 Lancer le projet
make
./minishell