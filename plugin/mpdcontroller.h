#pragma once
#include <Wrappers.h>
#include <chrono>
#include <mpd/client.h>

#include <string>
#include <vector>

/**
 * controller for mpd music player daemon
 * Uses libmpdclient for actual control of player
 */
class MPDController {
public:
  MPDController();
  MPDController(const std::string& host, int port);

  /**
   * returns true if connected to mpd
   */
  bool isConnected() const;

  /**
   * checks if connection is still alive and tries to reconnect if not
   * @return true if connected
   */
  bool checkConnection();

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

  /**
   * set playback position in the currently played track
   * @param percentage position in percent of total song duration
   */
  void setPlaybackPosition(float percentage);

  /**
   * flag indicating the mpd is playing a song or is paused
   */
  bool getPlaying();

  std::optional<std::vector<unsigned char>> readAlbumArt();

private:
  std::string getSongTag(mpd_tag_type tag) const;

  ConnectionWrapper m_mpdConnection;
  bool m_connected = false;
};
