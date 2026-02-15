#pragma once
#include "mpdcontroller.h"

#include <QObject>
#include <QImage>
#include <QTimer>

class MPDItem : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString title READ getTitle NOTIFY titleChanged)
    Q_PROPERTY(QString artist READ getArtist NOTIFY artistChanged)
    Q_PROPERTY(int duration READ getDuration NOTIFY durationChanged)
    Q_PROPERTY(int playedTime READ getPlayedTime NOTIFY playedTimeChanged)
    Q_PROPERTY(bool playing READ getPlaying NOTIFY playingChanged)
    Q_PROPERTY(QImage albumart READ getAlbumArt NOTIFY albumArtChanged)
    Q_PROPERTY(bool mpdConnected READ isConnected NOTIFY mpdConnectedChanged)

public:
    explicit MPDItem(QObject *parent = nullptr);
    ~MPDItem() override = default;

    QString getTitle() const;
    QString getArtist() const;
    int getPlayedTime() const;
    int getDuration() const;
    bool getPlaying() const;
    QImage getAlbumArt() const;

    bool isConnected() const;

    Q_INVOKABLE void nextSong();
    Q_INVOKABLE void previousSong();
    Q_INVOKABLE void togglePlay();
    Q_INVOKABLE void songPosition(qreal percentage);

signals:
    void titleChanged();
    void artistChanged();
    void durationChanged();
    void playedTimeChanged();
    void playingChanged();
    void albumArtChanged();
    void mpdConnectedChanged();

private slots:
    void updateStats();
    void updateAlbumArt();

private:
    void updateTitle();
    void updateArtist();
    void updatePlayState();
    void updatePlayedTime();
    void updateConnectionState();

    QString m_title;
    QString m_artist;
    int m_duration = 0;
    int m_playedTime = 0;
    bool m_playing = false;
    QImage m_albumArt;
    QTimer m_updateStats;

    bool m_initialArtSet = false;
    bool m_lastConnected = false;
    std::unique_ptr<MPDController> m_mpdController = nullptr;
};
