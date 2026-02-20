import QtQuick
import QtQuick.Layouts
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents

import com.github.jiriki.mpdclient as MpdClient

PlasmoidItem{

    id: mpdPlasmoid
    objectName: "mpdPlasmoid"
    implicitWidth: column.implicitWidth
    implicitHeight: column.implicitHeight

    Layout.minimumWidth: column.implicitWidth
    Layout.minimumHeight: column.implicitHeight
    Layout.preferredWidth: column.implicitWidth
    Layout.preferredHeight: column.implicitHeight 

    MpdClient.MPDItem {
        id: mpdItem
        host: plasmoid.configuration.host
        port: plasmoid.configuration.port

        Component.onCompleted: {
            initConnection()
        }
    }

    ColumnLayout {
        id: column
        anchors.fill: parent
        spacing: 10

        RowLayout {
            id: artAndTitleRow
            spacing: 10

            // album art if available
            MpdClient.AlbumArtImage {
                id: albumArt
                image: mpdItem.albumart
                Layout.minimumWidth: 50
                Layout.minimumHeight: 50
                Layout.preferredWidth: 100
                Layout.preferredHeight: 100
            }

            Column {
                // artist and title
                Layout.minimumWidth: 50
                Layout.preferredWidth: 200
                Layout.fillWidth: true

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
        RowLayout {
            id: timeRow
            spacing: 5
            Layout.alignment: Qt.AlignHCenter

            function formatTime(time)
            {
                var hours = Math.floor(time / (60 * 60))
                var time = time - hours * 60 * 60
                var minutes = Math.floor(time / 60)
                var time = time - minutes * 60
                var seconds = time % 60
                return hours.toString().padStart(2, '0') + ":" + minutes.toString().padStart(2, '0') + ":" +
                    seconds.toString().padStart(2, '0')
            }

            PlasmaComponents.Label {
                id: timePlayed
                Layout.minimumWidth: 50
                text: timeRow.formatTime(mpdItem.playedTime) 
            }

            PlasmaComponents.Slider {
                id: timeSlider
                Layout.minimumWidth: 50
                enabled: mpdItem.mpdConnected
                from: 0
                to: 100
                value: mpdItem.duration > 0 ? (100. * mpdItem.playedTime) / mpdItem.duration : 0
                
                onMoved: {
                    if (pressed){
                        mpdItem.songPosition(value)   
                    }
                }
            }

            PlasmaComponents.Label {
                id: timeTotal 
                Layout.minimumWidth: 50
                text: timeRow.formatTime(mpdItem.duration)
            }
        } // playback position

        // buttons to toggle play/pause
        // and select prev or next song
        RowLayout {
            id: controlRow
            spacing: 5
            Layout.alignment: Qt.AlignHCenter

            PlasmaComponents.Button {
                id: prev
                Layout.minimumWidth: 50
                Layout.maximumWidth: 50

                enabled: mpdItem.mpdConnected
                onClicked: mpdItem.previousSong()
                icon.name: "media-skip-backward"
            }

            PlasmaComponents.Button {
                id: play 
                Layout.minimumWidth: 50
                Layout.maximumWidth: 50

                enabled: mpdItem.mpdConnected
                onClicked: mpdItem.togglePlay()
                icon.name: mpdItem.playing ? "media-playback-pause": "media-play"
            }
            
            PlasmaComponents.Button {
                id: next 
                Layout.minimumWidth: 50
                Layout.maximumWidth: 50

                enabled: mpdItem.mpdConnected
                onClicked: mpdItem.nextSong()
                icon.name: "media-skip-forward"
            }
        } // song control row
    }
}
