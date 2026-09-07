// Colliau G.

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPalette>

#include <QSqlDriver>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlRecord>

#include <QString>

namespace Ui {class MainWindow;}

class MainWindow : public QMainWindow
{
        Q_OBJECT
public:
        explicit MainWindow(QWidget *parent = 0);
        ~MainWindow();
private slots:
        void on_ButtonBase_clicked();
        void on_ButtonTables_clicked();
        void get_elementsTableWidgetTables(int l, int c);

private:
        Ui::MainWindow *ui;
        QSqlDatabase db;
        bool dbOpen = 0;

};

#endif // MAINWINDOW_H
