#pragma once
#include "mpdcontroller.h"

#include <QObject>

class MPDItem : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString title READ getTitle NOTIFY titleChanged)
    Q_PROPERTY(QString artist READ getArtist NOTIFY artistChanged)
    Q_PROPERTY(bool mpdConnected READ isConnected CONSTANT)

public:
    explicit MPDItem(QObject *parent = nullptr);
    ~MPDItem() override = default;

    QString getTitle() const;
    QString getArtist() const;
    bool isConnected() const;

    Q_INVOKABLE void nextSong();
    Q_INVOKABLE void previousSong();
    Q_INVOKABLE void togglePlay();

signals:
    void titleChanged();
    void artistChanged();

private:
    std::unique_ptr<MPDController> m_mpdController = nullptr;
    int m_number;
};
