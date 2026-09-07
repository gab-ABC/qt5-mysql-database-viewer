# Qt5 MySQL Database Viewer

Application de bureau en C++/Qt5 permettant de se connecter à une base de données MySQL distante, de lister ses tables et d'afficher leur contenu dans une interface graphique.

Projet réalisé dans le cadre d'un TP BTS CIEL portant sur l'accès aux bases de données avec Qt5 (`QSqlDatabase`, `QSqlQuery`, `QSqlRecord`).

## Fonctionnalités

- **Connexion à une base MySQL distante** via un formulaire (adresse IP, login, mot de passe, nom de la base) — aucun identifiant n'est codé en dur dans le code, tout est saisi par l'utilisateur à l'exécution.
- **Connexion / déconnexion** avec retour visuel (message et couleur du label selon l'état de la connexion).
- **Listage des tables** de la base connectée (`SHOW TABLES`), affiché dans un tableau.
- **Affichage dynamique du contenu d'une table** : double-clic sur une table pour charger toutes ses colonnes et lignes, avec les noms de colonnes récupérés automatiquement via `QSqlRecord`.
- Interface figée en taille (670x420) avec tableaux en lecture seule (édition désactivée).

## Aperçu de l'interface

| Élément | Widget |
|---|---|
| Champs de connexion | `lineEdit_IP`, `lineEdit_Login`, `lineEdit_MDP` (champ masqué), `lineEdit_Base` |
| Bouton connexion/déconnexion | `ButtonBase` |
| Statut de connexion | `label_Connexion` |
| Liste des tables | `tableWidgetTables` (+ bouton `ButtonTables`) |
| Contenu de la table sélectionnée | `tableWidgetElements` |

## Prérequis

- [Qt5](https://www.qt.io/download) avec le module `Qt SQL`
- Un compilateur C++ compatible (MinGW, MSVC, GCC...)
- Une base de données MySQL accessible (locale ou distante)
- Les fichiers `libmysql.dll` (Windows) ou la bibliothèque MySQL client équivalente sur Linux, accessibles au runtime

## Installation et lancement

1. Cloner le dépôt :
   ```bash
   git clone https://github.com/<ton-pseudo>/qt5-mysql-database-viewer.git
   ```
2. Ouvrir le fichier `.pro` dans **Qt Creator**.
3. Vérifier que le module SQL est bien activé dans le `.pro` :
   ```
   QT += sql
   ```
4. Compiler et lancer le projet (Ctrl+R dans Qt Creator).
5. Renseigner les champs de connexion (IP, login, mot de passe, nom de la base) puis cliquer sur **Connexion**.

## Structure du projet

```
.
├── main.cpp          # Point d'entrée de l'application
├── mainwindow.h       # Déclaration de la classe principale et des slots
├── mainwindow.cpp      # Logique : connexion DB, requêtes SQL, remplissage des tableaux
├── mainwindow.ui       # Interface graphique (Qt Designer)
└── README.md
```

## Notes techniques

- Connexion à la base via `QSqlDatabase::addDatabase("QMYSQL")`.
- Requêtes exécutées avec `QSqlQuery` (`SHOW TABLES`, `SELECT * FROM <table>`).
- Les colonnes du tableau de résultats sont générées dynamiquement à partir de `QSqlRecord::fieldName()`, sans dépendre d'une structure de table fixe.

## Auteur

Colliau G. — projet réalisé dans le cadre du BTS CIEL.
