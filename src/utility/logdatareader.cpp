#include "logdatareader.h"

#include <QtConcurrent>

#include <QFile>
#include <QTextStream>
#include <QDate>

#include <QDebug>

LogDataReader::LogDataReader(QObject *parent)
    : QObject{parent}
{

}

bool LogDataReader::init(const QString &logfilePath, bool ignoreWarnings)
{
    QFile srcFile(logfilePath);

    if (!srcFile.open(QIODevice::ReadOnly)) {
        qDebug() << "Failed to open logfile. Reason:" << srcFile.errorString();
        return false;
    }

    if (!ignoreWarnings && srcFile.size() > 2'000'000) {
        emit parsingWarning("File is too large. Still want to process?");
        return true;
    }

    srcFile.close();

    m_rows.clear();
    QtConcurrent::run([this, logfilePath](){
        QMetaObject::invokeMethod(this, [this](){
            emit parsingProcess_parsingStarted();
        });
        QFile srcFile(logfilePath);
        if (!srcFile.open(QIODevice::ReadOnly)) {
            QMetaObject::invokeMethod(this, [this, errStr = srcFile.errorString()](){
                emit parsingWarning(QString("Failed to open logfile:\n%1").arg(errStr));
                emit parsingProcess_parsingComplete(false);
            });
            return;
        }

        qDebug() << "========================= READING LOGFILE";
        QMetaObject::invokeMethod(this, [this](){
            emit parsingProcess_parsingStatus("Reading logfile...");
        });
        auto lines = srcFile.readAll();

        QMetaObject::invokeMethod(this, [this](){
            emit parsingProcess_parsingStatus("Processing output...");
        });

        auto totalSize = lines.size();
        auto onePercentSymbols = (totalSize / 100.0);
        std::size_t currentStep {};

        QRegularExpression re(
                    QString("(%1.*?)(?=\n%1|$)").arg(LogParseConstants::dateFormat),
                    QRegularExpression::DotMatchesEverythingOption);
        auto matchIt = re.globalMatch(lines);

        while (matchIt.hasNext()) {
            auto nextMatch = matchIt.next();
            auto line = nextMatch.captured(1);

            // Parsing status
            auto deltaPercent = nextMatch.capturedStart() / onePercentSymbols;
            if (deltaPercent > currentStep) {
                currentStep = deltaPercent;
                emit parsingProcess_updatePercent(currentStep);
            }


            auto pRow = std::make_shared<LogDataRow>();
            if (!pRow->setData(line)) { continue; }
            m_rows.push_back(pRow);
        }
        qDebug() << "========================= READING LOGFILE COMPLETE";
        QMetaObject::invokeMethod(this, [this](){
            emit parsingProcess_parsingComplete(true);
        });
    });
    return true;
}

std::shared_ptr<LogDataRow> LogDataReader::getRow(std::size_t rowNo) const
{
    if (rowNo >= m_rows.size()) {
        return {};
    }
    return m_rows[rowNo];
}

std::size_t LogDataReader::getRowCount() const
{
    return m_rows.size();
}

const std::vector<std::shared_ptr<LogDataRow> > &LogDataReader::getRows() const
{
    return m_rows;
}
