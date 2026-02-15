#include "mpdcontroller.h"

#include <algorithm>
#include <mpd/client.h>
#include <mpd/song.h>
#include <mpd/status.h>

#include <array>
#include <string>

// TODO: split into controller and model
// TODO: get state of playback at beginning

MPDController::MPDController()
    : m_mpdConnection(makeConnection(nullptr, 0, 0)) {
  m_connected = m_mpdConnection != nullptr;
}

bool MPDController::isConnected() const { return m_connected; }

bool MPDController::checkConnection() {
  if (m_connected) {
    if (mpd_connection_get_error(m_mpdConnection.get()) != MPD_ERROR_SUCCESS) {
      m_connected = false;
    }
  }

  if (!m_connected) {
    m_mpdConnection = makeConnection(nullptr, 0, 0);
    m_connected = m_mpdConnection != nullptr;
  }

  return m_connected;
}

std::string MPDController::getCurrentTitle() const {
  return getSongTag(mpd_tag_type::MPD_TAG_TITLE);
}

std::string MPDController::getCurrentArtist() const {
  return getSongTag(mpd_tag_type::MPD_TAG_ARTIST);
}

std::string MPDController::getSongTag(mpd_tag_type tag) const {
  if (m_connected) {
    auto song = makeSong(m_mpdConnection.get());
    if (song != nullptr) {
      const char *value = mpd_song_get_tag(song.get(), tag, 0);
      return value ? value : "";
    }
  }
  return "";
}

bool MPDController::runNext() {
  if (m_connected) {
    return mpd_run_next(m_mpdConnection.get());
  }
  return false;
}

bool MPDController::runPrevious() {
  if (m_connected) {
    return mpd_run_previous(m_mpdConnection.get());
  }
  return false;
}

bool MPDController::togglePlay() {
  if (!m_connected) {
    return false;
  }

  auto status = makeStatus(m_mpdConnection.get());
  if (status == nullptr) {
    return false;
  }

  const auto state = mpd_status_get_state(status.get());
  if (MPD_STATE_STOP == state) {
    return mpd_run_play(m_mpdConnection.get());
  } else if (MPD_STATE_PAUSE == state) {
    return mpd_run_pause(m_mpdConnection.get(), false);
  } else {
    return mpd_run_pause(m_mpdConnection.get(), true);
  }
  return false;
}

std::optional<std::chrono::milliseconds> MPDController::getElapsedTime() {
  if (!m_connected) {
    return std::nullopt;
  }

  auto status = makeStatus(m_mpdConnection.get());
  if (status == nullptr) {
    return std::nullopt;
  }

  const auto elapsed = mpd_status_get_elapsed_ms(status.get());
  return {std::chrono::milliseconds(elapsed)};
}

std::optional<std::chrono::milliseconds> MPDController::getSongDuration() {
  if (!m_connected) {
    return std::nullopt;
  }

  auto song = makeSong(m_mpdConnection.get());
  if (song == nullptr) {
    return std::nullopt;
  }

  const auto duration = mpd_song_get_duration_ms(song.get());
  if (duration <= 0) {
    return std::nullopt;
  }
  return {std::chrono::milliseconds(duration)};
}

void MPDController::setPlaybackPosition(float percentage) {
  if (!m_connected) {
    return;
  }

  const auto songDuration = getSongDuration();
  if (!songDuration.has_value()) {
    return;
  }

  const auto position = percentage * songDuration.value();
  mpd_run_seek_current(
      m_mpdConnection.get(),
      std::chrono::duration_cast<std::chrono::seconds>(position).count(),
      false);
}

bool MPDController::getPlaying() {
  if (!m_connected) {
    return false;
  }

  auto status = makeStatus(m_mpdConnection.get());
  if (status == nullptr) {
    return false;
  }

  const auto state = mpd_status_get_state(status.get());
  return state == MPD_STATE_PLAY;
}

std::optional<std::vector<unsigned char>> MPDController::readAlbumArt() 
{
    std::vector<unsigned char> result;
    // read the URI of the album art
    if (!m_connected) {
        return std::nullopt;
    }

    auto song = makeSong(m_mpdConnection.get());
    if (song == nullptr) {
        return std::nullopt;
    }

    const char* uri = mpd_song_get_uri(song.get());
    if (uri == nullptr)
    {
        return std::nullopt;
    }

    unsigned offset = 0;
    int status = 1;
    std::vector<unsigned char> imageBuffer;
    while (status > 0) 
    {
        std::array<unsigned char, 8192> buffer;
        status = mpd_run_albumart(m_mpdConnection.get(), uri, offset, buffer.data(), buffer.size());
        if (status < -1)
        {
            std::cerr << "error receiving album art" << std::endl;
            return std::nullopt;
        }

        if (imageBuffer.size() + status < 32 * 8192)
        {
            std::copy(buffer.begin(), buffer.begin() + status, std::back_inserter(imageBuffer));
            offset += status;
        }
        else 
        {
            std::cerr << "image buffer overflow" << std::endl;
            return std::nullopt;
        }
    }
    
    return imageBuffer;
}

