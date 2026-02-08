#include "mpdcontroller.h"

#include <mpd/client.h>

#include <iostream>
#include <mpd/song.h>
#include <mpd/status.h>
#include <string>

// TODO: split into controller and model
// TODO: get state of playback at beginning

MPDController::MPDController() 
{
    m_mpdConnection = mpd_connection_new(nullptr, 0, 0);
    if (m_mpdConnection == nullptr)
    {
        std::cerr << "error creating connection to mpd daemon\n";
        return;
    }
    if (mpd_connection_get_error(m_mpdConnection) != MPD_ERROR_SUCCESS)
    {
        std::string errorMsg = mpd_connection_get_error_message(m_mpdConnection);
        std::cerr << errorMsg << '\n';
        mpd_connection_free(m_mpdConnection);
        return;
    }
    m_connected = true;
}

MPDController::~MPDController() 
{
    mpd_connection_free(m_mpdConnection);
    m_mpdConnection = nullptr;
}

bool MPDController::isConnected() const 
{
    return m_connected;
}

std::string MPDController::getCurrentTitle() const 
{
    return getSongTag(mpd_tag_type::MPD_TAG_TITLE);
}

std::string MPDController::getCurrentArtist() const 
{
    return getSongTag(mpd_tag_type::MPD_TAG_ARTIST);
}

std::string MPDController::getSongTag(mpd_tag_type tag) const
{
    if (m_connected)
    {
        auto* song = mpd_run_current_song(m_mpdConnection);
        if (song != nullptr) 
        {
            return mpd_song_get_tag(song, tag, 0);
        }
    }
    return "";
}

bool MPDController::runNext()
{
    if (m_connected)
    {
        return mpd_run_next(m_mpdConnection);
    }
    return false;
}

bool MPDController::runPrevious() 
{
    if (m_connected) {
        return mpd_run_previous(m_mpdConnection);
    }
    return false;
}

bool MPDController::togglePlay() 
{
    if (!m_connected)
    {
        return false;
    }
     
    // TODO: Wrapper object for status (RAII)
    auto* status = mpd_run_status(m_mpdConnection);
    if (status == nullptr)
    {
        return false;
    }
    
    const auto state = mpd_status_get_state(status);
    if (MPD_STATE_STOP == state) 
    {
        return mpd_run_play(m_mpdConnection);
    } else if (MPD_STATE_PAUSE == state) {
        return mpd_run_pause(m_mpdConnection, false);
    } else {
        return mpd_run_pause(m_mpdConnection, true);
    }
    return false;
}

std::optional<std::chrono::milliseconds> MPDController::getElapsedTime()
{
    if (!m_connected)
    {
        return std::nullopt;
    }

    auto* status = mpd_run_status(m_mpdConnection);
    if (status == nullptr) 
    {
        return std::nullopt;
    }

    const auto elapsed = mpd_status_get_elapsed_ms(status);
    return {std::chrono::milliseconds(elapsed)};
}

std::optional<std::chrono::milliseconds> MPDController::getSongDuration() 
{
    if (!m_connected)
    {
        return std::nullopt;
    }

    auto* song = mpd_run_current_song(m_mpdConnection);
    if (song == nullptr) 
    {
        return std::nullopt;
    }

    const auto duration = mpd_song_get_duration_ms(song);
    if (duration <= 0)
    {
        return std::nullopt;
    }
    return {std::chrono::milliseconds(duration)};
}
