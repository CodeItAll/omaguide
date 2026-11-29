import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 620
    height: 690
    minimumWidth: 400
    minimumHeight: 480
    visible: true
    title: qsTr("Omarchy Guide")
    color: "#14151a"

    Material.theme: Material.Dark
    Material.accent: theme.accent
    Material.roundedScale: theme.radius

    property bool quitConfirmed: false

    function send() {
        if (backend.ask(question.text, snippet.text)) {
            question.clear()
            snippet.clear()
            snippetBox.visible = false
        }
    }

    onClosing: function(event) {
        if (!quitConfirmed && (backend.busy || backend.messages.length || question.text
                               || snippet.text || backend.attachment.toString() || backend.recording)) {
            event.accepted = false
            quitDialog.open()
        }
    }

    Connections {
        target: backend
        function onFocusComposer() { question.forceActiveFocus() }
    }

    Shortcut {
        sequence: "Ctrl+R"
        context: Qt.ApplicationShortcut
        enabled: backend.actions.length > 0 && !backend.busy && !backend.recording
                 && !actionDialog.visible && !quitDialog.visible && !resetDialog.visible && !helpDialog.visible
        onActivated: actionDialog.open()
    }
    Shortcut { sequence: "Ctrl+Return"; context: Qt.ApplicationShortcut; enabled: !actionDialog.visible; onActivated: window.send() }
    Shortcut { sequence: "Ctrl+Q"; context: Qt.ApplicationShortcut; onActivated: window.close() }
    Shortcut { sequence: "Ctrl+D"; context: Qt.ApplicationShortcut; enabled: voice.checked; onActivated: backend.dictate() }
    Shortcut { sequence: "Ctrl+Shift+S"; context: Qt.ApplicationShortcut; onActivated: backend.capture() }
    Shortcut { sequence: "F1"; context: Qt.ApplicationShortcut; onActivated: helpDialog.open() }
    Shortcut { sequence: "?"; context: Qt.ApplicationShortcut; enabled: !question.activeFocus && !snippet.activeFocus; onActivated: helpDialog.open() }

    Item {
        anchors.fill: parent
        LayoutMirroring.enabled: Qt.application.layoutDirection === Qt.RightToLeft
        LayoutMirroring.childrenInherit: true

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 18
            spacing: 8

            RowLayout {
                Layout.fillWidth: true
                Label {
                    text: window.title
                    font.pixelSize: 23
                    font.bold: true
                    Layout.fillWidth: true
                }
                ComboBox {
                    model: backend.agents
                    currentIndex: backend.agents.indexOf(backend.agent)
                    enabled: !backend.busy && count > 1
                    Accessible.name: qsTr("Chat agent")
                    onActivated: backend.agent = currentText
                }
                ToolButton {
                    text: qsTr("New chat")
                    enabled: !backend.busy && !backend.recording
                    onClicked: resetDialog.open()
                }
                ToolButton { text: qsTr("Keys"); onClicked: helpDialog.open() }
            }

            Item {
                Layout.fillHeight: true
                Layout.fillWidth: true

                ColumnLayout {
                    width: parent.width
                    anchors.verticalCenter: parent.verticalCenter
                    visible: !backend.messages.length
                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Ask about your desktop")
                        font.pixelSize: 19
                    }
                    Repeater {
                        model: [qsTr("How do I open the terminal?"),
                                qsTr("How do I focus the window on the right?"),
                                qsTr("What should I learn next?")]
                        delegate: Button {
                            required property string modelData
                            text: modelData
                            Layout.fillWidth: true
                            onClicked: {
                                question.text = modelData
                                question.forceActiveFocus()
                            }
                        }
                    }
                }

                ListView {
                    id: chat
                    anchors.fill: parent
                    visible: count > 0
                    clip: true
                    spacing: 10
                    model: backend.messages
                    onCountChanged: Qt.callLater(positionViewAtEnd)
                    ScrollBar.vertical: ScrollBar {}
                    delegate: Rectangle {
                        required property var modelData
                        width: ListView.view.width - 14
                        height: message.implicitHeight + 24
                        color: modelData.role === "you" ? "#292d3a" : "#202229"
                        radius: theme.radius
                        ColumnLayout {
                            id: message
                            x: 12
                            y: 12
                            width: parent.width - 24
                            spacing: 5
                            Label {
                                text: modelData.role === "you" ? qsTr("You") : qsTr("Guide")
                                color: theme.accent
                                font.bold: true
                            }
                            TextEdit {
                                Layout.fillWidth: true
                                text: modelData.body
                                textFormat: TextEdit.PlainText
                                wrapMode: TextEdit.Wrap
                                color: "#f0f1f5"
                                font.pixelSize: 14
                                readOnly: true
                                selectByMouse: true
                            }
                        }
                    }
                }
            }

            Button {
                text: qsTr("Run shortcut… (Ctrl+R)")
                visible: backend.actions.length > 0
                enabled: !backend.busy && !backend.recording
                onClicked: actionDialog.open()
            }

            Label {
                Layout.fillWidth: true
                text: backend.status
                visible: text.length > 0
                wrapMode: Text.Wrap
                font.pixelSize: 12
            }

            RowLayout {
                visible: backend.attachment.toString().length > 0
                Image {
                    source: backend.attachment
                    cache: false
                    Layout.preferredWidth: 144
                    Layout.preferredHeight: 72
                    fillMode: Image.PreserveAspectFit
                    Accessible.name: qsTr("Screenshot preview")
                }
                Button {
                    text: qsTr("Remove region")
                    enabled: !backend.busy
                    onClicked: backend.removeAttachment()
                }
            }

            ScrollView {
                id: snippetBox
                Layout.fillWidth: true
                Layout.preferredHeight: 86
                visible: false
                TextArea {
                    id: snippet
                    placeholderText: qsTr("Paste a log line or configuration snippet")
                    wrapMode: TextEdit.WrapAnywhere
                }
            }

            TextField {
                id: question
                objectName: "question"
                Layout.fillWidth: true
                placeholderText: qsTr("Ask a question…")
                maximumLength: 8000
                focus: true
                onAccepted: window.send()
            }

            Flow {
                Layout.fillWidth: true
                spacing: 5
                Button {
                    text: qsTr("Capture region")
                    enabled: !backend.busy && !backend.recording && backend.acceptsImages
                    onClicked: backend.capture()
                }
                Button {
                    text: qsTr("Text snippet")
                    checkable: true
                    checked: snippetBox.visible
                    onClicked: {
                        snippetBox.visible = checked
                        if (checked) snippet.forceActiveFocus()
                    }
                }
                Switch {
                    id: voice
                    text: qsTr("Voice")
                    enabled: !backend.recording && !backend.busy
                }
                Button {
                    visible: voice.checked
                    text: backend.recording ? qsTr("Stop dictation") : qsTr("Dictate")
                    enabled: !backend.busy
                    onClicked: backend.dictate()
                }
                Button {
                    text: backend.replying ? qsTr("Cancel reply") : qsTr("Send")
                    highlighted: true
                    enabled: backend.replying || (!backend.busy && question.text.trim().length > 0 && !backend.recording)
                    onClicked: backend.replying ? backend.cancel() : window.send()
                }
            }

            Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                font.pixelSize: 11
                color: "#aab1c0"
                text: backend.agent
                      ? qsTr("Send shares the question, recent chat, active shortcuts and attachments with %1.").arg(backend.agent)
                        + (backend.acceptsImages ? "" : " " + qsTr("Choose Codex for screen regions."))
                      : qsTr("No supported agent was found. The guide can still look up active shortcuts.")
            }
        }
    }

    Dialog {
        id: actionDialog
        objectName: "actionDialog"
        anchors.centerIn: parent
        width: Math.min(window.width - 32, 525)
        title: qsTr("Run an Omarchy shortcut")
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        onOpened: {
            actionList.currentIndex = 0
            actionList.forceActiveFocus()
        }
        onAccepted: backend.runAction(actionList.currentIndex)

        ListView {
            id: actionList
            objectName: "actionList"
            implicitHeight: Math.min(backend.actions.length * 54, 216)
            clip: true
            model: backend.actions
            focus: true
            Keys.onUpPressed: actionList.decrementCurrentIndex()
            Keys.onDownPressed: actionList.incrementCurrentIndex()
            Keys.onReturnPressed: actionDialog.accept()
            Keys.onEnterPressed: actionDialog.accept()

            delegate: ItemDelegate {
                required property int index
                required property string modelData
                width: ListView.view.width
                height: 54
                text: modelData
                highlighted: ListView.isCurrentItem
                onClicked: actionList.currentIndex = index
                onDoubleClicked: actionDialog.accept()
            }
            ScrollBar.vertical: ScrollBar {}
        }
    }

    Dialog {
        id: helpDialog
        anchors.centerIn: parent
        title: qsTr("Keyboard shortcuts")
        modal: true
        standardButtons: Dialog.Close
        Label {
            text: qsTr("Enter or Ctrl+Enter · Send question\nCtrl+Shift+S · Capture region\nCtrl+D · Start or stop dictation when Voice is on\nCtrl+R · Choose a shortcut from the reply\nF1 or ? · Show shortcuts\nCtrl+Q · Quit")
        }
    }

    Dialog {
        id: resetDialog
        anchors.centerIn: parent
        title: qsTr("Start a new chat?")
        modal: true
        standardButtons: Dialog.Yes | Dialog.Cancel
        onAccepted: {
            backend.clear()
            question.clear()
            snippet.clear()
            snippetBox.visible = false
            question.forceActiveFocus()
        }
    }

    Dialog {
        id: quitDialog
        objectName: "quitDialog"
        anchors.centerIn: parent
        title: qsTr("Quit and clear this chat?")
        modal: true
        standardButtons: Dialog.Yes | Dialog.Cancel
        onAccepted: {
            window.quitConfirmed = true
            window.close()
        }
    }
}
