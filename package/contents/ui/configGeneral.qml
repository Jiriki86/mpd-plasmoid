import QtQuick 2.0
import QtQuick.Controls 2.5 as QQC2
import org.kde.kirigami 2.4 as Kirigami

Kirigami.FormLayout {
    id: page

    property alias cfg_host: host.text  
    property alias cfg_port: port.text

    QQC2.TextField {
        id: host
        Kirigami.FormData.label: i18n("Host:")
    }
    QQC2.TextField {
        id: port
        Kirigami.FormData.label: i18n("Port:")
    }
}
