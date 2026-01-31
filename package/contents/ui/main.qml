import QtQuick
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents

import com.github.jiriki.mpdclient as MpdClient

PlasmoidItem{

    id: mpdPlasmoid
    objectName: "mpdPlasmoid"

    MpdClient.MPDItem {
        id: mpdItem
        number: 123
    }

    PlasmaComponents.Button {
        text: mpdItem.number
        onClicked: mpdItem.randomize()
    }
}
