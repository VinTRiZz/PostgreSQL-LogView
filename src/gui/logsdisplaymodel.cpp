#include "logsdisplaymodel.h"

#include <QColor>
#include <QRegularExpression>

#include <QDebug>

LogsDisplayModel::LogsDisplayModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void LogsDisplayModel::setReader(LogDataReader *pReader)
{
    m_pLogReader = pReader;
    connect(m_pLogReader, &LogDataReader::parsingProcess_parsingStarted,
            this, [this](){ beginResetModel(); m_visibleRows.clear(); });
    connect(m_pLogReader, &LogDataReader::parsingProcess_parsingComplete,
            this, [this](){ updateFilter(); endResetModel(); });
}

void LogsDisplayModel::setSearchWord(const QString &searchWord)
{
    m_filterText = searchWord;
    updateFilter();
}

void LogsDisplayModel::setDisplayLogtype(uint8_t lt)
{
    m_filterLt = lt;
    updateFilter();
}

QVariant LogsDisplayModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole &&
            section == 0) {
        return "Logs";
    }
    return {};
}

int LogsDisplayModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    if (!m_pLogReader) {
        return 0;
    }
    return m_visibleRows.size();
}

int LogsDisplayModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return 1;
}

QVariant LogsDisplayModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || !m_pLogReader ||
        (index.row() < 0 || m_visibleRows.size() < index.row()))
        return QVariant();

    auto rowD = *m_visibleRows[index.row()];

    if (role == R_message) {
        return rowD.getMessage();
    }
    if (role == R_type) { return rowD.getType(); }

    switch (role)
    {
    case Qt::DisplayRole: return rowD.getMessage();
    case Qt::ToolTipRole: return QString("%1 : %2").arg(rowD.getTimestamp().toString("hh:mm:ss"), rowD.getTypeString());
    case Qt::BackgroundRole:
    {
        switch (rowD.getType())
        {
        case LT_Debug:      return QColor(210, 56, 198, 50);
        case LT_Warning:    return QColor(220, 180, 50, 50);
        case LT_Error:      return QColor(210, 56, 33, 50);
        case LT_Decription: return QColor(147, 220, 133, 50);
        default: return {};
        }
        break;
    }
    case Qt::DecorationRole:
        {
            switch (rowD.getType())
            {
            case LT_Debug:      return QColor(210, 56, 198);
            case LT_Notice:     return QColor(147, 220, 133);
            case LT_Warning:    return QColor(220, 180, 78);
            case LT_Error:      return QColor(210, 56, 33);
            case LT_Decription: return QColor(90, 80, 110, 210);
            default: return {};
            }
        }
        break;
    }

    return QVariant();
}

void LogsDisplayModel::updateFilter()
{
    beginResetModel();
    auto& totalRows = m_pLogReader->getRows();
    m_visibleRows.clear();
    m_visibleRows.reserve(totalRows.size());
    auto regexp = QRegularExpression(m_filterText, QRegularExpression::DotMatchesEverythingOption | QRegularExpression::CaseInsensitiveOption);
    if (m_filterLt == LT_None) {
        for (auto& r : totalRows) {
            if (r->getMessage().contains(regexp)) {
                m_visibleRows.push_back(r);
            }
        }
    } else {
        for (auto& r : totalRows) {
            if (bool(m_filterLt & r->getType()) &&
                r->getMessage().contains(regexp)) {
                m_visibleRows.push_back(r);
            }
        }
    }
    endResetModel();
}
