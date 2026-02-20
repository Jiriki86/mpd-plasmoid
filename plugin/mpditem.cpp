#include "mpditem.h"

#include <QDebug>
#include <QObject>
#include <QRandomGenerator>

MPDItem::MPDItem(QObject *parent) : QObject(parent), m_updateStats(parent) {
  connect(&m_updateStats, &QTimer::timeout, this, &MPDItem::updateStats);
  connect(this, &MPDItem::artistChanged, this, &MPDItem::updateAlbumArt);
  connect(this, &MPDItem::titleChanged, this, &MPDItem::updateAlbumArt);
  updateStats();
  m_updateStats.start(1000);
}

QString MPDItem::getTitle() const { return m_title; }

QString MPDItem::getArtist() const { return m_artist; }

int MPDItem::getPlayedTime() const { return m_playedTime; }

int MPDItem::getDuration() const { return m_duration; }

bool MPDItem::getPlaying() const { return m_playing; }

QImage MPDItem::getAlbumArt() const { return m_albumArt; }

bool MPDItem::isConnected() const { 
  if (m_mpdController == nullptr){
      return false;
  }  
  return m_mpdController->isConnected();
}

QString MPDItem::getHost() const {
    return m_host;
}

int MPDItem::getPort() const {
    return m_port;
}

void MPDItem::nextSong() {
  if (m_mpdController != nullptr && m_mpdController->runNext()) {
    emit titleChanged();
    emit artistChanged();
  }
}

void MPDItem::previousSong() {
  if (m_mpdController != nullptr && m_mpdController->runPrevious()) {
    emit titleChanged();
    emit artistChanged();
  }
}

void MPDItem::togglePlay() {
  if (m_mpdController == nullptr){
      return;
  }  
  m_mpdController->togglePlay();
  updatePlayState();
}

void MPDItem::initConnection() {
  m_mpdController = std::make_unique<MPDController>(m_host.toStdString(), m_port);
}

void MPDItem::updateStats() {
  if (m_mpdController == nullptr){
      return;
  }  
  updateConnectionState();

  if (!isConnected()) {
    return;
  }

  updateTitle();
  updateArtist();
  updatePlayState();
  updatePlayedTime();
}

void MPDItem::updateAlbumArt() {
  if (m_mpdController == nullptr){
      return;
  }  
  if (!m_mpdController->isConnected()){
      return;
  }

  const auto artData = m_mpdController->readAlbumArt();
  if (!artData.has_value()){
      return;
  }

  const auto albumArt = QImage::fromData(QByteArray::fromRawData(
      reinterpret_cast<const char *>(artData->data()), artData->size()));
  if (albumArt != m_albumArt) {
     m_albumArt = albumArt;
     emit albumArtChanged();
  }
}

void MPDItem::songPosition(qreal percentage) {
  if (m_mpdController == nullptr){
      return;
  }  
  m_mpdController->setPlaybackPosition(static_cast<float>(percentage) / 100.);
}

void MPDItem::setHost(const QString& host) {
    if (m_host != host){
        m_host = host;
        changeConnection();
        emit hostChanged();
    }
}

void MPDItem::setPort(int port){
    if (m_port != port) {
        m_port = port;
        changeConnection();
        emit portChanged();
    }
}

void MPDItem::changeConnection(){
    m_mpdController.reset();
    m_mpdController = std::make_unique<MPDController>(m_host.toStdString(), m_port);
}

void MPDItem::updateConnectionState() {
  const bool connected = m_mpdController->checkConnection();
  if (connected != m_lastConnected) {
    m_lastConnected = connected;
    emit mpdConnectedChanged();
  }

  if (!connected) {
    if (m_title != "Disconnected") {
      m_title = "MPD server not running";
      emit titleChanged();
    }
    if (!m_artist.isEmpty()) {
      m_artist = "";
      emit artistChanged();
    }
  }
}

void MPDItem::updateTitle() {
  if (m_mpdController == nullptr){
      return;
  }  
  if (!m_mpdController->isConnected()) {
    return;
  }

  const auto title = QString::fromStdString(m_mpdController->getCurrentTitle());
  if (title != m_title) {
    m_title = title;
    emit titleChanged();
  }
}

void MPDItem::updateArtist() {
  if (m_mpdController == nullptr){
      return;
  }  
  if (!m_mpdController->isConnected()) {
    return;
  }

  const auto artist =
      QString::fromStdString(m_mpdController->getCurrentArtist());
  if (artist != m_artist) {
    m_artist = artist;
    emit artistChanged();
  }
}

void MPDItem::updatePlayState() {
  if (m_mpdController == nullptr){
      return;
  }  
  if (!m_mpdController->isConnected()) {
    return;
  }

  const auto playing = m_mpdController->getPlaying();
  if (playing != m_playing) {
    m_playing = playing;
    emit playingChanged();
  }
}

void MPDItem::updatePlayedTime() {
  if (m_mpdController == nullptr){
      return;
  }  
  if (!m_mpdController->isConnected()) {
    return;
  }

  const auto playedTime = m_mpdController->getElapsedTime();
  const auto totalDuration = m_mpdController->getSongDuration();
  if (!playedTime.has_value() || !totalDuration.has_value()) {
    return;
  }

  const auto durationSec = (totalDuration->count() / 1000); 
  if (m_duration != durationSec && durationSec != 0) {
    m_duration = durationSec;
    emit durationChanged();
  }

  const auto playedTimeSec = (playedTime->count() / 1000); 
  if (m_playedTime != playedTimeSec) {
    m_playedTime = playedTimeSec;
    emit playedTimeChanged();
  }
}
