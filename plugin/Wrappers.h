#pragma once
#include <mpd/client.h>
#include <iostream>
#include <memory>

template<class T, auto Destroy>
using unique_c_ptr = std::unique_ptr<T, std::integral_constant<decltype(Destroy), Destroy>>;

using StatusWrapper = unique_c_ptr<mpd_status, mpd_status_free>;
using SongWrapper = unique_c_ptr<mpd_song, mpd_song_free>;
using ConnectionWrapper = unique_c_ptr<mpd_connection, mpd_connection_free>;

inline StatusWrapper makeStatus(mpd_connection* connection)
{
    return StatusWrapper(mpd_run_status(connection));
}

inline SongWrapper makeSong(mpd_connection* connection)
{
    return SongWrapper(mpd_run_current_song(connection));
}

inline ConnectionWrapper makeConnection(const char* host, unsigned int port, unsigned int timeout) 
{
    auto* connection = mpd_connection_new(host, port, timeout);
    if (connection == nullptr)
    {
        std::cerr << "error creating connection to mpd daemon\n";
        return ConnectionWrapper{nullptr};
    }
    if (mpd_connection_get_error(connection) != MPD_ERROR_SUCCESS)
    {
        std::string errorMsg = mpd_connection_get_error_message(connection);
        std::cerr << errorMsg << '\n';
        mpd_connection_free(connection);
        return ConnectionWrapper{nullptr};
    }
    return ConnectionWrapper(connection);
}

