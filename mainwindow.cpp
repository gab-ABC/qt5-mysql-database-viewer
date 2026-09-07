// Colliau G.

#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
        QMainWindow(parent),
        ui(new Ui::MainWindow)
{
        ui->setupUi(this);
        this->setFixedSize(670, 420);
        db = QSqlDatabase::addDatabase("QMYSQL");
        ui->ButtonTables->setDisabled(1);
        ui->tableWidgetTables->setEditTriggers(QAbstractItemView::NoEditTriggers);             // On désactive la possibilité de modifier une cellule
        ui->tableWidgetElements->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->lineEdit_MDP->setEchoMode(QLineEdit::Password);                                    // Ce filtre peut être appliqué (et je l'ai fait) depuis le Designer. Cette ligne permet juste de voir comment le coder
        ui->tableWidgetElements->setVisible(false);
        ui->tableWidgetTables->horizontalHeader()->setVisible(false);                          // On retire les numéros de l'axe Horizontal
        ui->tableWidgetTables->verticalHeader()->setVisible(false);                            // On retire les numéros de l'axe Vertical
        //ui->tableWidgetElements->horizontalHeader()->setVisible(false);
        ui->tableWidgetElements->verticalHeader()->setVisible(false);
        ui->tableWidgetElements->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tableWidgetTables->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // On veut que la cellule prenne tout le tableau et ne laisse pas des trous

        connect(ui->tableWidgetTables, &QTableWidget::cellDoubleClicked,this, &MainWindow::get_elementsTableWidgetTables);
}

MainWindow::~MainWindow()
{
        delete ui;
}

void MainWindow::on_ButtonBase_clicked()
{
        if(!dbOpen) // Pour pouvoir se connecter et se déconnecter de la base, cet opération logique est nécessaire
                {
                        QString ip    = ui->lineEdit_IP->text();
                        QString login = ui->lineEdit_Login->text();
                        QString mdp   = ui->lineEdit_MDP->text();
                        QString base  = ui->lineEdit_Base->text();
                        if(!ip.isEmpty() && !login.isEmpty() && !mdp.isEmpty() && !base.isEmpty())
                                {
                                        db.setDatabaseName(base);
                                        db.setUserName(login);
                                        db.setPassword(mdp);
                                        db.setHostName(ip);
                                        if (db.open())
                                                {
                                                        dbOpen = 1; // dbOpen = Vrai
                                                        QPalette palette = ui->label_Connexion->palette(); // Un objet QPalette obligatoire pour changer une couleur
                                                        palette.setColor(QPalette::WindowText, QColor(0,205,0));
                                                        ui->label_Connexion->setPalette(palette);
                                                        ui->label_Connexion->setText("Connecté à la base : " + base);
                                                        ui->ButtonBase->setText("Déconnecter");
                                                        ui->ButtonTables->setDisabled(0);
                                                } else {
                                                        dbOpen = 0; // dbOpen = Faux
                                                        QPalette palette = ui->label_Connexion->palette(); // Un objet QPalette obligatoire pour changer une couleur
                                                        palette.setColor(QPalette::WindowText, QColor(205,0,0));
                                                        ui->label_Connexion->setPalette(palette);
                                                        ui->label_Connexion->setText("Échec de connexion");
                                                }
                                } else ui->label_Connexion->setText("Veuillez remplir tous les champs");
                } else {
                        db.close();
                        dbOpen = !dbOpen; // dbOpen = Faux
                        ui->tableWidgetElements->setRowCount(0);
                        ui->tableWidgetTables->setRowCount(0);
                        ui->tableWidgetElements->setVisible(false);
                        ui->ButtonTables->setDisabled(1);
                        ui->ButtonBase->setText("Connexion");QPalette palette = ui->label_Connexion->palette(); // Un objet QPalette obligatoire pour changer une couleur
                        palette.setColor(QPalette::WindowText, QColor(0,0,205));
                        ui->label_Connexion->setPalette(palette);
                        ui->label_Connexion->setText("Connexion terminée");
                }
}

void MainWindow::on_ButtonTables_clicked()
{
        QSqlQuery query;
        ui->tableWidgetTables->setRowCount(0);
        ui->tableWidgetTables->setColumnCount(1);
        if (query.exec("SHOW TABLES"))
                {
                        int i = 0;
                        while (query.next())
                                {
                                        QString value = query.value(0).toString();  // On récupère la première valeur de la requête
                                        ui->tableWidgetTables->insertRow(i);
                                        QTableWidgetItem* item = new QTableWidgetItem(value);
                                        item->setTextAlignment(Qt::AlignCenter);    // On centre les éléments
                                        ui->tableWidgetTables->setItem(i, 0, item); // On incrémente le résultat dans la cellule
                                        i++;
                                }
                }
}

void MainWindow::get_elementsTableWidgetTables(int l, int c)
{
        QTableWidgetItem* selectedTable = ui->tableWidgetTables->item(l, c);
        if (selectedTable != nullptr) ui->labelTableSelect->setText(selectedTable->text()); // On ajoute le nom de la base sélectionné au label
        // -------------------------------- //
        QSqlQuery query;
        QString queryStr = QString("SELECT * FROM %1").arg(selectedTable->text()); // Syntaxe SQL - On remplace dynamiquement un argument
        if (query.exec(queryStr))
                {
                        ui->tableWidgetElements->setRowCount(0); // Sécurité pour effacer correctement le tableau
                        QSqlRecord rec = query.record();
                        int nbChamps = rec.count();              // On compte le nombre d'élément retournés
                        ui->tableWidgetElements->setColumnCount(nbChamps);
                        QStringList headers;
                        for (int col = 0; col < nbChamps; col++) headers << rec.fieldName(col); // On récupère et stocke les champs
                        ui->tableWidgetElements->setHorizontalHeaderLabels(headers);            // On incrémente et remplace les champs
                        int i = 0;
                        while (query.next())
                                {
                                        ui->tableWidgetElements->insertRow(i);
                                        for (int col = 0; col < nbChamps; col++) // Boucle sur toutes les colonnes dynamiquement
                                                {
                                                        QString value = query.value(col).toString();
                                                        QTableWidgetItem* item = new QTableWidgetItem(value);
                                                        item->setTextAlignment(Qt::AlignCenter);
                                                        ui->tableWidgetElements->setItem(i, col, item);
                                                }
                                        i++;
                                }
                }
        ui->tableWidgetElements->setVisible(true); // On n'affiche qu'à la fin quand tous les éléments sont chargés
}
