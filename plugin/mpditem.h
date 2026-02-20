#pragma once
#include "mpdcontroller.h"

#include <QObject>
#include <QImage>
#include <QTimer>

class MPDItem : public QObject
{
    Q_OBJECT

    // to qml
    Q_PROPERTY(QString title READ getTitle NOTIFY titleChanged)
    Q_PROPERTY(QString artist READ getArtist NOTIFY artistChanged)
    Q_PROPERTY(int duration READ getDuration NOTIFY durationChanged)
    Q_PROPERTY(int playedTime READ getPlayedTime NOTIFY playedTimeChanged)
    Q_PROPERTY(bool playing READ getPlaying NOTIFY playingChanged)
    Q_PROPERTY(QImage albumart READ getAlbumArt NOTIFY albumArtChanged)
    Q_PROPERTY(bool mpdConnected READ isConnected NOTIFY mpdConnectedChanged)

    // from qml
    Q_PROPERTY(QString host READ getHost WRITE setHost NOTIFY hostChanged)
    Q_PROPERTY(int port READ getPort WRITE setPort NOTIFY portChanged)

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
    QString getHost() const;
    int getPort() const;

    Q_INVOKABLE void nextSong();
    Q_INVOKABLE void previousSong();
    Q_INVOKABLE void togglePlay();
    Q_INVOKABLE void songPosition(qreal percentage);
    Q_INVOKABLE void initConnection();

public slots:
    void setHost(const QString& host);
    void setPort(int port);

signals:
    void titleChanged();
    void artistChanged();
    void durationChanged();
    void playedTimeChanged();
    void playingChanged();
    void albumArtChanged();
    void mpdConnectedChanged();
    void hostChanged();
    void portChanged();

private slots:
    void updateStats();
    void updateAlbumArt();

private:
    void updateTitle();
    void updateArtist();
    void updatePlayState();
    void updatePlayedTime();
    void updateConnectionState();
    void changeConnection();

    QString m_title;
    QString m_artist;
    int m_duration = 0;
    int m_playedTime = 0;
    bool m_playing = false;
    QImage m_albumArt;
    QTimer m_updateStats;

    QString m_host;
    int m_port = 0;

    bool m_initialArtSet = false;
    bool m_lastConnected = false;
    std::unique_ptr<MPDController> m_mpdController = nullptr;
};
