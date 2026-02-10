import QtQuick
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

    Column {
        id: column
        anchors.fill: parent

        // album art if available
        MpdClient.AlbumArtImage {
            id: albumArt
            height: 50
            width: 50
            
            Connections {
                target: mpdItem
                function onAlbumArtChanged(){ albumArt.image = mpdItem.albumart }
            }
        }

        // artist and title
        PlasmaComponents.Label {
            text: mpdItem.artist
        }
        PlasmaComponents.Label {
            text: mpdItem.title
        }

        // current playback time of song
        Row {
            id: timeRow
            anchors.horizontalCenter: column.horizontalCenter

            PlasmaComponents.Label {
                id: timePlayed
                text: Math.floor(mpdItem.playedTime / 60) + ":" + mpdItem.playedTime % 60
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
                text: Math.floor(mpdItem.duration / 60) + ":" + mpdItem.duration % 60
            }

        }
        // buttons to toggle play/pause
        // and select prev or next song
        Row {
            id: controlRow
            anchors.horizontalCenter: column.horizontalCenter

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

        }
    }

}
