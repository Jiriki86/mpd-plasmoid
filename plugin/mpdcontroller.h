#pragma once
#include <mpd/client.h>

#include <string> 

/**
 * controller for mpd music player daemon
 * Uses libmpdclient for actual control of player
 */
class MPDController {
public:
    MPDController();
    ~MPDController();

    /**
     * returns true if connected to mpd 
     */
    bool isConnected() const;
    /**
     * returns title of current song in playlist
     */
    std::string getCurrentTitle() const;
    /**
     * returns artist for current song in playlist
     */
    std::string getCurrentArtist() const;

    bool runNext();

    bool runPrevious();

    bool togglePlay(); 
private:

    std::string getSongTag(mpd_tag_type tag) const;

    mpd_connection* m_mpdConnection = nullptr;
    bool m_connected = false;
};
