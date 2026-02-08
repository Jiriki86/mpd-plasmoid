#pragma once
#include "mpdcontroller.h"

#include <QObject>
#include <QTimer>

class MPDItem : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString title READ getTitle NOTIFY titleChanged)
    Q_PROPERTY(QString artist READ getArtist NOTIFY artistChanged)
    Q_PROPERTY(bool mpdConnected READ isConnected CONSTANT)
    Q_PROPERTY(float percentagePlayed READ getPlayedTime NOTIFY playedTimeChanged)

    public:
    explicit MPDItem(QObject *parent = nullptr);
    ~MPDItem() override = default;

    QString getTitle() const;
    QString getArtist() const;
    bool isConnected() const;
    float getPlayedTime() const;

    Q_INVOKABLE void nextSong();
    Q_INVOKABLE void previousSong();
    Q_INVOKABLE void togglePlay();
    Q_INVOKABLE void songPosition(qreal percentage);

signals:
    void titleChanged();
    void artistChanged();
    void playedTimeChanged();

private slots:
    void updateStats();

private:
    QTimer m_updateStats;
    std::unique_ptr<MPDController> m_mpdController = nullptr;
    int m_number;
};
