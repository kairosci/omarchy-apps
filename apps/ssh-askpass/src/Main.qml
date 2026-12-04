import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: window

    width: 460
    height: 236
    minimumWidth: 380
    maximumWidth: 640
    minimumHeight: 236
    maximumHeight: 300
    visible: true
    title: qsTr("SSH authentication")
    color: theme.background
    flags: Qt.Dialog | Qt.WindowStaysOnTopHint
    modality: Qt.ApplicationModal

    Material.theme: theme.light ? Material.Light : Material.Dark
    Material.accent: theme.accent
    Material.background: theme.background
    Material.foreground: theme.foreground

    readonly property bool rightToLeft: Qt.application.layoutDirection === Qt.RightToLeft
    property bool completed: false

    function submit() {
        const passphrase = passphraseField.text
        passphraseField.clear()
        completed = true
        askpass.accept(passphrase)
        window.close()
    }

    function reject() {
        passphraseField.clear()
        completed = true
        askpass.cancel()
        window.close()
    }

    onClosing: {
        passphraseField.clear()
        if (!completed) askpass.cancel()
    }

    Shortcut { sequence: "Escape"; onActivated: window.reject() }

    Item {
        anchors.fill: parent
        LayoutMirroring.enabled: window.rightToLeft
        LayoutMirroring.childrenInherit: true

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 24
            spacing: 14

            Label {
                Layout.fillWidth: true
                text: askpass.prompt
                color: theme.foreground
                wrapMode: Text.Wrap
                maximumLineCount: 3
                elide: Text.ElideRight
            }

            TextField {
                id: passphraseField
                Layout.fillWidth: true
                placeholderText: qsTr("Passphrase")
                echoMode: TextInput.Password
                selectByMouse: true
                focus: true
                onAccepted: window.submit()
            }

            RowLayout {
                Layout.fillWidth: true
                Item { Layout.fillWidth: true }
                Button {
                    text: qsTr("Cancel")
                    onClicked: window.reject()
                }
                Button {
                    id: acceptButton
                    text: qsTr("Unlock")
                    highlighted: true
                    onClicked: window.submit()
                    contentItem: Label {
                        text: acceptButton.text
                        color: theme.accentForeground
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }
        }
    }

    Component.onCompleted: passphraseField.forceActiveFocus()
}
