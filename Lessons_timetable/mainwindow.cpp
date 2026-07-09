#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), m_model(new TimetableModel(this)), m_proxyModel(new QSortFilterProxyModel(this)) {
    ui->setupUi(this);

    m_proxyModel->setSourceModel(m_model);
    m_proxyModel->setFilterKeyColumn(-1);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);

    ui->tableView->setModel(m_proxyModel);
    ui->tableView->setSortingEnabled(true);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_btnAdd_clicked() {
    m_model->insertRow(m_model->rowCount());
}

void MainWindow::on_btnDelete_clicked() {
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите строку для удаления");
        return;
    }
    for (int i = selected.size() - 1; i >= 0; --i) {
        QModelIndex sourceIndex = m_proxyModel->mapToSource(selected[i]);
        m_model->removeRow(sourceIndex.row());
    }
}

void MainWindow::on_btnSave_clicked() {
    QString filter = "JSON Files (*.json);;CSV Files (*.csv)";
    QString selectedFilter;
    QString filePath = QFileDialog::getSaveFileName(this, "Сохранить файл", "", filter, &selectedFilter);

    if (filePath.isEmpty()) return;

    bool success = false;
    if (selectedFilter.contains("json")) success = m_model->saveToJson(filePath);
    else if (selectedFilter.contains("csv")) success = m_model->saveToCsv(filePath);

    if (!success) QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл.");
}

void MainWindow::on_btnLoad_clicked() {
    QString filter = "JSON Files (*.json);;CSV Files (*.csv)";
    QString selectedFilter;
    QString filePath = QFileDialog::getOpenFileName(this, "Открыть файл", "", filter, &selectedFilter);

    if (filePath.isEmpty()) return;

    bool success = false;
    if (selectedFilter.contains("json")) success = m_model->loadFromJson(filePath);
    else if (selectedFilter.contains("csv")) success = m_model->loadToCsv(filePath);

    if (!success) QMessageBox::critical(this, "Ошибка", "Не удалось загрузить файл или формат поврежден.");
}

void MainWindow::on_txtSearch_textChanged(const QString &text) {
    m_proxyModel->setFilterFixedString(text);
}