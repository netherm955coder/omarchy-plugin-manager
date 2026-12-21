import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
ApplicationWindow {
    id: win
    width: 1050; height: 720; minimumWidth: 680; minimumHeight: 480
    visible: true; title: "Omarchy Plugin Manager"; color: "#101013"
    Material.theme: Material.Dark
    Material.accent: theme.accent
    Shortcut { sequence: "Ctrl+Q"; onActivated: Qt.quit() }
    Shortcut { sequence: "Ctrl+R"; onActivated: backend.refresh() }
    ColumnLayout { anchors.fill: parent; anchors.margins: 20; spacing: 12
        Label { text: "Omarchy Plugin Manager"; font.pixelSize: 26; font.bold: true; Layout.fillWidth: true }
    RowLayout { Layout.fillWidth: true
        TextField { id: search; Layout.fillWidth: true; placeholderText: qsTr("Search plugins") }
        Button { text: qsTr("Refresh"); onClicked: backend.refresh() }
    }
    RowLayout { Layout.fillWidth: true
        TextField { id: repo; Layout.fillWidth: true; placeholderText: qsTr("GitHub HTTPS repository URL") }
        Button { text: qsTr("Add"); onClicked: { actionName="add"; target=repo.text; confirm.open() } }
    }
    ListView { id: list; Layout.fillWidth: true; Layout.fillHeight: true; clip: true
        model: backend.plugins.filter(p => String(p.name + p.id + p.kinds).toLowerCase().includes(search.text.toLowerCase()))
        delegate: Rectangle { required property var modelData; required property int index; width: list.width; height: 74; color: index % 2 ? "#202024" : "#17171b"
            ColumnLayout { anchors.fill: parent; anchors.margins: 8
                Label { text: modelData.name + "  ·  " + modelData.id; font.bold: true; elide: Text.ElideRight; Layout.fillWidth: true }
                RowLayout { Layout.fillWidth: true
                    Label { text: modelData.kinds.join(", ") + (modelData.enabled ? qsTr(" · enabled") : qsTr(" · disabled")); Layout.fillWidth: true }
                    Button { text: modelData.enabled ? qsTr("Disable") : qsTr("Enable"); enabled: modelData.canDisable; onClicked: { actionName=modelData.enabled ? "disable" : "enable"; target=modelData.id; confirm.open() } }
                    Button { text: qsTr("Update"); enabled: !modelData.firstParty; onClicked: { actionName="update"; target=modelData.id; confirm.open() } }
                    Button { text: qsTr("Remove"); enabled: !modelData.firstParty; onClicked: { actionName="remove"; target=modelData.id; confirm.open() } }
                }
            }
        }
    }
        Label { objectName: "status"; text: backend.status; Layout.fillWidth: true; wrapMode: Text.Wrap; color: theme.accent }
    }
    property string actionName: ""
    property string target: ""
    Dialog { id: confirm; title: qsTr("Confirm plugin action"); modal: true; anchors.centerIn: Overlay.overlay; standardButtons: Dialog.Ok | Dialog.Cancel
        onAccepted: backend.operate(actionName,target)
        Label { text: actionName + "  " + target; wrapMode: Text.Wrap; width: 440 }
    }
}
