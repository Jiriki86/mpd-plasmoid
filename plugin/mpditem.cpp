#include "mpditem.h"

#include <QDebug>
#include <QObject>
#include <QRandomGenerator>

MPDItem::MPDItem(QObject *parent)
    : QObject(parent)
    , m_updateStats(parent)
    , m_number(0)

{
    m_mpdController = std::make_unique<MPDController>();
    connect(&m_updateStats, &QTimer::timeout, this, &MPDItem::updateStats);
    m_updateStats.start(1000);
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

float MPDItem::getPlayedTime() const 
{
    // TODO: improve handling for this (make member and error)
    if (!m_mpdController->isConnected())
    {
        return 0;
    }

    const auto elapsedTime = m_mpdController->getElapsedTime();
    const auto totalDuration = m_mpdController->getSongDuration();
    if (!elapsedTime.has_value() || !totalDuration.has_value())
    {
        return 0;
    }
    const float percentage = static_cast<float>((*elapsedTime).count())/((*totalDuration).count());
    return percentage * 100; 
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

void MPDItem::updateStats()
{
    getPlayedTime();
    emit playedTimeChanged();
}


void MPDItem::songPosition(qreal percentage) 
{
    m_mpdController->setPlaybackPosition(static_cast<float>(percentage) / 100.);
}
