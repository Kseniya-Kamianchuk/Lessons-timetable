#ifndef TIMETABLEMODEL_H
#define TIMETABLEMODEL_H

#include <QAbstractTableModel>
#include <QTime>
#include <QVector>

struct TimetableRow {
    int lessonNumber;
    QString subject;
    QString teacher;
    QString classroom;
    QString type;

    TimetableRow(int num, const QString &sub, const QString &teach, const QString &room, const QString &t)
        : lessonNumber(num), subject(sub), teacher(teach), classroom(room), type(t) {}
};

class TimetableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit TimetableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
    bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;

    bool saveToJson(const QString &filePath) const;
    bool loadFromJson(const QString &filePath);
    bool saveToCsv(const QString &filePath) const;
    bool loadToCsv(const QString &filePath);

    static std::pair<QTime, QTime> calculateTime(int lessonNumber);

private:
    QVector<TimetableRow> m_data;
    QStringList m_headers;
};

#endif // TIMETABLEMODEL_H