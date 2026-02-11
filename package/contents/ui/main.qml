import QtQuick
import QtQuick.Layouts
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents

import com.github.jiriki.mpdclient as MpdClient

PlasmoidItem{

    id: mpdPlasmoid
    objectName: "mpdPlasmoid"
    width: 400
    height: 200 

    MpdClient.MPDItem {
        id: mpdItem
    }

    ColumnLayout {
        id: column
        anchors.fill: parent
        spacing: 10

        RowLayout {
            spacing: 10

            // album art if available
            MpdClient.AlbumArtImage {
                id: albumArt
                Layout.minimumWidth: 50
                Layout.minimumHeight: 50
                Layout.preferredWidth: 100
                Layout.preferredHeight: 100
                Layout.fillWidth: true

                Connections {
                    target: mpdItem
                    function onAlbumArtChanged(){ albumArt.image = mpdItem.albumart }
                }
            }

            Column {
                // artist and title
                Layout.fillWidth: true
                Layout.minimumWidth: 50
                Layout.minimumHeight: 50

                PlasmaComponents.Label {
                    text: mpdItem.artist
                    width: parent.width
                    clip: true
                }
                PlasmaComponents.Label {
                    text: mpdItem.title
                    width: parent.width
                    clip: true
                }
            }
        } // art and title/artist row

        // current playback time of song
        Row {
            id: timeRow

            function formatTime(time)
            {
                var hours = Math.floor(time / (60 * 60))
                var minutes = Math.floor(time / 60)
                var seconds = time % 60
                return hours.toString().padStart(2, '0') + ":" + minutes.toString().padStart(2, '0') + ":" +
                    seconds.toString().padStart(2, '0')
            }

            PlasmaComponents.Label {
                id: timePlayed
                text: timeRow.formatTime(mpdItem.playedTime) 
            }

            PlasmaComponents.Slider {
                id: timeSlider
                from: 0
                to: 100
                value: (100. * mpdItem.playedTime)/mpdItem.duration 
                
                onMoved: {
                    mpdItem.songPosition(value)   
                }
            }

            PlasmaComponents.Label {
                id: timeTotal 
                text: timeRow.formatTime(mpdItem.duration)
            }
        } // playback position

        // buttons to toggle play/pause
        // and select prev or next song
        Row {
            id: controlRow

            PlasmaComponents.Button {
                id: prev

                enabled: mpdItem.mpdConnected
                onClicked: mpdItem.previousSong()
                icon.name: "media-skip-backward"
            }

            PlasmaComponents.Button {
                id: play 

                enabled: mpdItem.mpdConnected
                onClicked: mpdItem.togglePlay()
                icon.name: mpdItem.playing ? "media-playback-pause": "media-play"
            }
            
            PlasmaComponents.Button {
                id: next 

                enabled: mpdItem.mpdConnected
                onClicked: mpdItem.nextSong()
                icon.name: "media-skip-forward"
            }
        } // song control row
    }

}
