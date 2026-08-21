#include "logdatarow.h"

#include <QDebug>

#include <QRegularExpression>

bool LogDataRow::setData(QString iData)
{
    QRegularExpression re(LogParseConstants::LOGFORMAT_REGEXP, QRegularExpression::DotMatchesEverythingOption);
    auto match = re.match(iData);
    if (!match.hasMatch()) {
        qDebug() << "====> [LOG PARSING ERROR] INVALID DATA FORMAT: " << iData.toUtf8().data();
        return false;
    }

    auto timestamp = match.captured(1);
    m_timestamp = QDateTime::fromString(timestamp, "yyyy-MM-dd hh:mm:ss.zzz");

    auto typS = match.captured(7);
    if (typS.isEmpty()) {
        qDebug() << "====> [LOG PARSING ERROR] INVALID TYPE FORMAT: " << iData;
        return false;
    }
    auto typ = typS.split(":").front();
    m_type = LT_None;
    if (typ.contains("DEBUG")) { m_type = LT_Debug; } else
    if (typ == "СООБЩЕНИЕ" || typ == "NOTICE" || typ == "QUERY" || typ == "DETAIL") { m_type = LT_Notice; } else
    if (typ == "ПРЕДУПРЕЖДЕНИЕ" || typ == "WARNING") { m_type = LT_Warning; } else
    if (typ == "ОШИБКА" || typ == "ERROR" || typ == "PANIC") { m_type = LT_Error; } else
    { m_type = LT_Decription; }

    m_message = match.captured(9);

    return true;
}

QDateTime LogDataRow::getTimestamp() const
{
    return m_timestamp;
}

LogType LogDataRow::getType() const
{
    return m_type;
}

QString LogDataRow::getTypeString() const
{
    switch (m_type)
    {
    case LT_None:       return "TEXT";
    case LT_Debug:      return "DEBUG";
    case LT_Decription: return "CONTEXT";
    case LT_Notice:     return "NOTE";
    case LT_Warning:    return "WARN";
    case LT_Error:      return "ERR";
    }
    return {};
}

QString LogDataRow::getMessage() const
{
    return m_message;
}

QString LogDataRow::getLocation() const
{
    return m_location;
}
