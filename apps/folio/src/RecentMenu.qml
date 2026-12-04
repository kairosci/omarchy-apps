import QtQuick

// Actions for the Recents view in the sidebar.
FolioMenu {
    id: recentMenu
    trackShift: true

    signal clearRequested()

    function show(near, at, ignoreInitialShift) {
        syncShift(ignoreInitialShift)
        openAt(near, at)
        currentIndex = 0
    }

    FolioMenuItem {
        text: qsTr("Clear Recents")
        onTriggered: recentMenu.clearRequested()
    }
}
