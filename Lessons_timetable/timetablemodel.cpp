#include "timetablemodel.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QTextStream>
#include <QColor>
#include <QBrush>

TimetableModel::TimetableModel(QObject *parent) : QAbstractTableModel(parent) {
    m_headers << "Пара" << "Время" << "Предмет" << "Преподаватель" << "Аудитория" << "Тип";

    m_data.append({1, "Математический анализ", "А.А.Леваков", "1008", "Лекция"});
    m_data.append({2, "Математический анализ", "А.А.Леваков", "441", "Практика"});
    m_data.append({3, "Английский язык", "Ситникова", "400", "Практика"});
    m_data.append({4, "Физкультура", "Веремейчик", "-", "Практика"});

    m_data.append({1, "РКПП", "Пазюра", "1008", "Лекция"});
    m_data.append({3, "Математический анализ", "А.А.Леваков", "1008", "Лекция"});
    m_data.append({4, "Математический анализ", "А.А.Леваков", "441", "Практика"});

    m_data.append({2, "Линейная алгебра", "Б.Б.Комраков", "1008", "Лекция"});
    m_data.append({3, "Линейная алгебра", "Б.Б.Комраков", "443", "Практика"});
    m_data.append({4, "ДМиМЛ", "Г.П.Волчкова", "541", "Практика"});
}

std::pair<QTime, QTime> TimetableModel::calculateTime(int lessonNumber) {
    QTime start;
    if (lessonNumber == 4) {
        start = QTime(13, 0);
    } else if (lessonNumber < 4) {
        int totalMinutes = (8 * 60 + 15) + (lessonNumber - 1) * (80 + 10);
        start = QTime(totalMinutes / 60, totalMinutes % 60);
    } else {
        int totalMinutes = (13 * 60) + (lessonNumber - 4) * (80 + 10);
        start = QTime(totalMinutes / 60, totalMinutes % 60);
    }
    return {start, start.addSecs(80 * 60)};
}

int TimetableModel::rowCount(const QModelIndex &) const { return m_data.size(); }
int TimetableModel::columnCount(const QModelIndex &) const { return m_headers.size(); }

QVariant TimetableModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= m_data.size()) return QVariant();

    const auto &row = m_data[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
        case 0: return row.lessonNumber;
        case 1: {
            auto [start, end] = calculateTime(row.lessonNumber);
            return QString("%1 - %2").arg(start.toString("HH:mm")).arg(end.toString("HH:mm"));
        }
        case 2: return row.subject;
        case 3: return row.teacher;
        case 4: return row.classroom;
        case 5: return row.type;
        }
    }

    if (role == Qt::BackgroundRole) {
        if (row.type.toLower().contains("лекция")) return QBrush(QColor(230, 245, 230));
        if (row.type.toLower().contains("практика")) return QBrush(QColor(230, 230, 250));
    }
    return QVariant();
}

QVariant TimetableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) return m_headers[section];
    return QVariant();
}

Qt::ItemFlags TimetableModel::flags(const QModelIndex &index) const {
    if (!index.isValid()) return Qt::NoItemFlags;
    if (index.column() == 1) return Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    return Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable;
}

bool TimetableModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    if (index.isValid() && role == Qt::EditRole) {
        auto &row = m_data[index.row()];
        switch (index.column()) {
        case 0: {
            int val = value.toInt();
            if (val < 1 || val > 10) return false;
            row.lessonNumber = val;
            emit dataChanged(this->index(index.row(), 1), this->index(index.row(), 1));
            break;
        }
        case 2: row.subject = value.toString(); break;
        case 3: row.teacher = value.toString(); break;
        case 4: row.classroom = value.toString(); break;
        case 5: row.type = value.toString(); break;
        default: return false;
        }
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}

bool TimetableModel::insertRows(int row, int count, const QModelIndex &parent) {
    beginInsertRows(parent, row, row + count - 1);
    for (int i = 0; i < count; ++i) {
        m_data.insert(row, {1, "Новый предмет", "Преподаватель", "Ауд.", "Лекция"});
    }
    endInsertRows();
    return true;
}

bool TimetableModel::removeRows(int row, int count, const QModelIndex &parent) {
    if (row < 0 || row + count > m_data.size()) return false;
    beginRemoveRows(parent, row, row + count - 1);
    m_data.remove(row, count);
    endRemoveRows();
    return true;
}

bool TimetableModel::saveToJson(const QString &filePath) const {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) return false;
    QJsonArray array;
    for (const auto &row : m_data) {
        QJsonObject obj;
        obj["lesson"] = row.lessonNumber;
        obj["subject"] = row.subject;
        obj["teacher"] = row.teacher;
        obj["classroom"] = row.classroom;
        obj["type"] = row.type;
        array.append(obj);
    }
    file.write(QJsonDocument(array).toJson());
    return true;
}

bool TimetableModel::loadFromJson(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return false;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray()) return false;

    beginResetModel();
    m_data.clear();
    for (QJsonValueRef val : doc.array()) {
        QJsonObject obj = val.toObject();
        m_data.append({obj["lesson"].toInt(), obj["subject"].toString(), obj["teacher"].toString(), obj["classroom"].toString(), obj["type"].toString()});
    }
    endResetModel();
    return true;
}

bool TimetableModel::saveToCsv(const QString &filePath) const {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream stream(&file);
    for (const auto &row : m_data) {
        stream << row.lessonNumber << ";" << row.subject << ";" << row.teacher << ";" << row.classroom << ";" << row.type << "\n";
    }
    return true;
}

bool TimetableModel::loadToCsv(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    QTextStream stream(&file);
    QVector<TimetableRow> newData;
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        QStringList tokens = line.split(";");
        if (tokens.size() < 5) continue;
        newData.append({tokens[0].toInt(), tokens[1], tokens[2], tokens[3], tokens[4]});
    }
    if (newData.isEmpty()) return false;
    beginResetModel();
    m_data = newData;
    endResetModel();
    return true;
}