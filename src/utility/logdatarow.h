#pragma once

#include <QString>
#include <QDateTime>

namespace LogParseConstants
{

const auto dateFormat = "[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2}:[0-9]{2}.[0-9]{3}";
const auto senderFormat = "[a-zA-Z_]*@[a-zA-Z_]*";
const auto addressFormat = "[^ ]*";
const auto vxidFormat = "vxid:[0-9]*\\/*[0-9]*";
const auto txidFormat = "txid:[0-9]*\\/*[0-9]*";
const auto agentFormat = "(?:[^\\]]*|\\[н/д\\]|\\[unknown\\])";
const auto logMessageContextFormat =
        QString("(%1) MSK [0-9]+ (%2) from (%3) \\[(%4 %5)\\] \\[(%6)\\] ").arg(
            dateFormat
            , senderFormat
            , addressFormat
            , vxidFormat
            , txidFormat
            , agentFormat
);

const auto stateFormat = "[a-zA-Z ]*";

const auto msgEnTypeFormat = "LOG|PANIC|FATAL|ERROR|WARNING|DETAIL|HINT|CONTEXT|QUERY|DEBUG";
const auto msgRuTypeFormat = "СООБЩЕНИЕ|ОШИБКА|ПРЕДУПРЕЖДЕНИЕ|ПОДРОБНОСТИ|ВАЖНО|ПОДСКАЗКА|КОНТЕКСТ|ЗАПРОС|ОПЕРАТОР";
const auto msgTypeFormat = QString("?:%1|%2").arg(msgEnTypeFormat, msgRuTypeFormat);
const auto logMessageDataFormat =
        QString("\\[(%1)\\] ((%2))\\: (SQL-оператор\\:)? (.*)").arg(
            stateFormat
            , msgTypeFormat
);

const auto LOGFORMAT_REGEXP = logMessageContextFormat + logMessageDataFormat;

}

enum LogType : uint8_t
{
    LT_None         = 0b0001'1111,
    LT_Debug        = 0b0000'0001,
    LT_Notice       = 0b0000'0010,
    LT_Warning      = 0b0000'0100,
    LT_Error        = 0b0000'1000,
    LT_Decription   = 0b0001'0000,
};


class LogDataRow
{
public:
    bool setData(QString iData);

    QDateTime getTimestamp() const;
    LogType getType() const;
    QString getTypeString() const;
    QString getMessage() const;
    QString getLocation() const;

private:
    QDateTime m_timestamp;
    LogType m_type {LT_None};
    QString m_message;
    QString m_location;
};
