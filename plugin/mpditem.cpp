#include "mpditem.h"

#include <QDebug>
#include <QObject>
#include <QRandomGenerator>

MPDItem::MPDItem(QObject *parent)
    : QObject(parent)
    , m_number(0)
{
    m_mpdController = std::make_unique<MPDController>();
}

QString MPDItem::getTitle() const 
{
    if (m_mpdController->isConnected())
    {
        return QString::fromStdString(m_mpdController->getCurrentTitle());
    }
    return "";
}

QString MPDItem::getArtist() const 
{
    if (m_mpdController->isConnected())
    {
        return QString::fromStdString(m_mpdController->getCurrentArtist());
    }
    return "";
}

bool MPDItem::isConnected() const 
{
    return m_mpdController->isConnected();
}

void MPDItem::nextSong() 
{
    if(m_mpdController->runNext())
    {
        emit titleChanged();
        emit artistChanged();
    }
}

void MPDItem::previousSong() 
{
    if(m_mpdController->runPrevious()) 
    {
        emit titleChanged();
        emit artistChanged();
    }
}

void MPDItem::togglePlay() 
{
    m_mpdController->togglePlay();
}
