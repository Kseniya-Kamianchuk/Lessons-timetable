#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSortFilterProxyModel>
#include "timetablemodel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnAdd_clicked();
    void on_btnDelete_clicked();
    void on_btnSave_clicked();
    void on_btnLoad_clicked();
    void on_txtSearch_textChanged(const QString &text);

private:
    Ui::MainWindow *ui;
    TimetableModel *m_model;
    QSortFilterProxyModel *m_proxyModel;
};
#endif // MAINWINDOW_H