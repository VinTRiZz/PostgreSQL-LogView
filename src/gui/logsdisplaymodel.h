#pragma once

#include <QAbstractTableModel>

#include "src/utility/logdatareader.h"

class LogsDisplayModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit LogsDisplayModel(QObject *parent = nullptr);

    enum Roles
    {
        R_message = Qt::UserRole + 100,
        R_type,
    };

    void setReader(LogDataReader *pReader);

    // Filtering
    void setSearchWord(const QString& searchWord);
    void setDisplayLogtype(uint8_t lt);

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

private:
    LogDataReader* m_pLogReader;
    std::vector<std::shared_ptr<LogDataRow> > m_visibleRows;

    QString m_filterText {".*"};
    uint8_t m_filterLt {LT_None};

    void updateFilter();
};
