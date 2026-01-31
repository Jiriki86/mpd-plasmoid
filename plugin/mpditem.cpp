#include "mpditem.h"

#include <QDebug>
#include <QObject>
#include <QRandomGenerator>

MPDItem::MPDItem(QObject *parent)
    : QObject(parent)
    , m_number(0)
{
    qDebug() << "MPDItem() constructor";
}

MPDItem::~MPDItem() = default;

int MPDItem::number() const
{
    return m_number;
}

void MPDItem::setNumber(int number)
{
    if (number != m_number) {
        m_number = number;
        qDebug() << "setNumber" << m_number;
        Q_EMIT numberChanged();
    }
}

void MPDItem::randomize()
{
    const int min = 0;
    const int max = 10000;
    int val = (QRandomGenerator::global()->bounded((max - min + 1)) + min);
    qDebug() << "randomize(" << min << "," << max << ") =" << val;
    setNumber(val);
}
