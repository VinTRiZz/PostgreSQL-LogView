#pragma once

#include <QObject>

#include <memory>
#include <vector>
#include <optional>

#include "logdatarow.h"

class LogDataReader : public QObject
{
    Q_OBJECT
public:
    explicit LogDataReader(QObject *parent = nullptr);

    bool init(const QString& logfilePath, bool ignoreWarnings = false);

    std::shared_ptr<LogDataRow> getRow(std::size_t rowNo) const;
    std::size_t getRowCount() const;

    const std::vector<std::shared_ptr<LogDataRow> >& getRows() const;

signals:
    void parsingWarning(const QString& warnText);

    void parsingProcess_parsingStarted();
    void parsingProcess_parsingStatus(const QString& parsingStatus);
    void parsingProcess_updatePercent(double curPercent);
    void parsingProcess_parsingComplete(bool isSucceed);

private:
    std::vector<std::shared_ptr<LogDataRow> > m_rows;
};

