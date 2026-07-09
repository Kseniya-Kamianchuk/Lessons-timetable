#include <QtTest>
#include "timetablemodel.h"

class Tst_Timetable : public QObject {
    Q_OBJECT

private slots:
    void testRowCountAndColumnCount();
    void testInsertRow();
    void testRemoveRow();
    void testEditCellAndValidation();
    void testTimeCalculation();
    void testSaveAndLoadJson();
};

void Tst_Timetable::testRowCountAndColumnCount() {
    TimetableModel model;
    QCOMPARE(model.rowCount(), 10);
    QCOMPARE(model.columnCount(), 6);
}

void Tst_Timetable::testInsertRow() {
    TimetableModel model;
    int initialRows = model.rowCount();
    QVERIFY(model.insertRow(initialRows));
    QCOMPARE(model.rowCount(), initialRows + 1);
}

void Tst_Timetable::testRemoveRow() {
    TimetableModel model;
    int initialRows = model.rowCount();
    QVERIFY(model.removeRow(0));
    QCOMPARE(model.rowCount(), initialRows - 1);
}

void Tst_Timetable::testEditCellAndValidation() {
    TimetableModel model;
    QModelIndex subjectIndex = model.index(0, 2);
    QVERIFY(model.setData(subjectIndex, "Математика", Qt::EditRole));
    QCOMPARE(model.data(subjectIndex).toString(), QString("Математика"));

    QModelIndex lessonIndex = model.index(0, 0);
    QVERIFY(!model.setData(lessonIndex, 25, Qt::EditRole));
}

void Tst_Timetable::testTimeCalculation() {
    auto [start1, end1] = TimetableModel::calculateTime(1);
    QCOMPARE(start1, QTime(8, 15));
    QCOMPARE(end1, QTime(9, 35));

    auto [start4, end4] = TimetableModel::calculateTime(4);
    QCOMPARE(start4, QTime(13, 0));
}

void Tst_Timetable::testSaveAndLoadJson() {
    TimetableModel modelSave;
    modelSave.insertRow(0);
    modelSave.setData(modelSave.index(0, 2), "Тест Файла");

    QString testPath = "test_timetable.json";
    QVERIFY(modelSave.saveToJson(testPath));

    TimetableModel modelLoad;
    QVERIFY(modelLoad.loadFromJson(testPath));

    QCOMPARE(modelLoad.data(modelLoad.index(0, 2)).toString(), QString("Тест Файла"));

    QFile::remove(testPath);
}

QTEST_MAIN(Tst_Timetable)
#include "tst_timetable.moc"