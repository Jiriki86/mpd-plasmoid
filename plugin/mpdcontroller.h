#pragma once
#include <chrono>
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

  /**
   * run next song in playlist
   */
  bool runNext();

  /**
   * run previous song in playlist
   */
  bool runPrevious();

  /**
   * start/stop playback of current song
   */
  bool togglePlay();

  // get elapsed time from status struct
  /**
   * get elapsed time of currently played song
   */
  std::optional<std::chrono::milliseconds> getElapsedTime();
  // get total length of song from song struct
  /**
   * get total length of current song
   */
  std::optional<std::chrono::milliseconds> getSongDuration();

private:
  std::string getSongTag(mpd_tag_type tag) const;

  mpd_connection *m_mpdConnection = nullptr;
  bool m_connected = false;
};
