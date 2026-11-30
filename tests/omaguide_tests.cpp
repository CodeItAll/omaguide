#include <QFile>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QScopeGuard>
#include <QTemporaryDir>
#include <QtTest>

#include "../src/backend.h"
#include "../src/theme.h"
#include "../src/translator.h"

class GuideTest : public QObject {
    Q_OBJECT
private slots:
    void ranksActiveTerminalBinding() {
        const QString bindings = "SUPER + RETURN → Terminal\nSUPER + LEFT → Focus left\n";
        QCOMPARE(Backend::matchingBindings("How do I open the command line?", bindings),
                 QString("SUPER + RETURN → Terminal"));
    }

    void asksAndRemembersFromTheWindow() {
        QTemporaryDir tools;
        QVERIFY(tools.isValid());
        QFile herdrConfig(tools.filePath("herdr.toml"));
        QVERIFY(herdrConfig.open(QIODevice::WriteOnly));
        herdrConfig.write("[keys]\nprefix = \"ctrl+space\" # private_comment\n"
                          "split_vertical = [\"prefix+v\", \"alt+shift+enter\"]\n"
                          "[[keys.command]]\ncommand = \"private_command\"\n");
        herdrConfig.close();
        const auto previousHerdrConfig = qgetenv("HERDR_CONFIG_PATH");
        const auto restoreHerdrConfig = qScopeGuard([&] {
            if (previousHerdrConfig.isNull())
                qunsetenv("HERDR_CONFIG_PATH");
            else
                qputenv("HERDR_CONFIG_PATH", previousHerdrConfig);
        });
        qputenv("HERDR_CONFIG_PATH", herdrConfig.fileName().toUtf8());
        writeExecutable(tools.filePath("omarchy-menu-keybindings"),
                        "#!/bin/sh\nprintf 'SUPER + RETURN → Terminal\\nSUPER + K → Keybindings\\n'\n");
        writeExecutable(tools.filePath("herdr"), R"SH(#!/bin/sh
[ "$1" = "--default-config" ] || exit 1
printf '[keys]\n# split_vertical = "prefix+f12"\n[server]\nsecret_setting = true\n'
)SH");
        writeExecutable(tools.filePath("codex"), R"SH(#!/bin/sh
prompt=$(cat)
case "$prompt" in
  *"secret_setting"*|*"private_comment"*|*"private_command"*) exit 1 ;;
esac
case "$prompt" in
  *"include prefix sequences and direct shortcuts"*"Herdr TUI shortcuts:"*"Ctrl+B"*"prefix+f12"*"Configured Herdr [keys] overrides"*"ctrl+space"*"prefix+v"*"alt+shift+enter"*"Current question:"*"Give me a Herdr cheat sheet"*)
    reply="For a side-by-side split, press Ctrl+Space, release, then press v." ;;
  *"User: How do I open the terminal?"*) reply="Next, try switching workspaces." ;;
  *"SUPER + RETURN → Terminal"*) reply="Press Super + Enter to open the terminal or Super + K to see keybindings." ;;
  *) exit 1 ;;
esac
printf '{"type":"item.completed","item":{"type":"agent_message","text":"%s"}}\n' "$reply"
)SH");
        writeExecutable(tools.filePath("omarchy-default-agent"), "#!/bin/sh\necho codex\n");
        writeExecutable(tools.filePath("grok"), R"SH(#!/bin/sh
[ "$1" = "--prompt-file" ] || exit 1
case "$(cat "$2")" in
  *"Set up a first project workspace"*"Check the shell is in your project"*"Current question:"*"How do I set up a Herdr workspace?"*)
    printf 'Start Herdr in your project folder and split a pane.\n' ;;
  *"User: How do I open the terminal?"*) printf 'Next, try switching workspaces.\n' ;;
  *) exit 1 ;;
esac
)SH");
        writeExecutable(tools.filePath("hyprctl"), R"SH(#!/bin/sh
[ "$1" = dispatch ] && [ "$2" = 'hl.dsp.exec_cmd("omarchy-menu-keybindings")' ] || exit 1
printf 'ok\n'
)SH");
        const auto path = qgetenv("PATH");
        qputenv("PATH", tools.path().toUtf8() + ":" + path);

        Translator translator(tools.filePath("language"));
        Theme theme(tools.path());
        Backend backend;
        QQuickStyle::setStyle("Material");
        QQmlApplicationEngine engine;
        engine.rootContext()->setContextProperty("theme", &theme);
        engine.rootContext()->setContextProperty("translator", &translator);
        engine.rootContext()->setContextProperty("backend", &backend);
        engine.load(QUrl("qrc:/Main.qml"));
        QVERIFY(!engine.rootObjects().isEmpty());
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        QVERIFY(window);
        auto *question = window->findChild<QObject *>("question");
        QVERIFY(question);
        QVERIFY(question->setProperty("text", "How do I open the terminal?"));
        QVERIFY(QMetaObject::invokeMethod(window, "send"));
        QTRY_COMPARE(backend.messages().size(), 2);
        QCOMPARE(backend.messages().last().toMap().value("body").toString(),
                 QString("Press Super + Enter to open the terminal or Super + K to see keybindings."));

        QCOMPARE(backend.actions().size(), 2);
        auto *actionDialog = window->findChild<QObject *>("actionDialog");
        auto *actionList = window->findChild<QObject *>("actionList");
        QVERIFY(actionDialog);
        QVERIFY(actionList);

        QTest::keyClick(window, Qt::Key_R, Qt::ControlModifier);
        QTRY_VERIFY(actionDialog->property("visible").toBool());
        QTest::keyClick(window, Qt::Key_Escape);
        QTRY_VERIFY(!actionDialog->property("visible").toBool());
        QVERIFY(backend.status().isEmpty());

        QTest::keyClick(window, Qt::Key_R, Qt::ControlModifier);
        QTRY_VERIFY(actionDialog->property("visible").toBool());
        QTRY_VERIFY(actionList->property("activeFocus").toBool());
        QTest::keyClick(window, Qt::Key_Down);
        QTRY_COMPARE(actionList->property("currentIndex").toInt(), 1);
        QTest::keyClick(window, Qt::Key_Return);
        QTRY_VERIFY(!actionDialog->property("visible").toBool());
        QTRY_COMPARE(backend.status(), QString("Shortcut action sent to Omarchy."));

        QCOMPARE(backend.agents(), QStringList({"Codex", "Grok"}));
        QCOMPARE(backend.agent(), QString("Codex"));
        backend.setAgent("Grok");
        QCOMPARE(backend.agent(), QString("Grok"));
        QVERIFY(!backend.acceptsImages());
        QVERIFY(question->setProperty("text", "What should I learn next?"));
        QTest::keyClick(window, Qt::Key_Return, Qt::ControlModifier);
        QTRY_COMPARE(backend.messages().size(), 4);
        QCOMPARE(backend.messages().last().toMap().value("body").toString(),
                 QString("Next, try switching workspaces."));
        QTest::qWait(150);
        const auto screenshotPath = qEnvironmentVariable("OMAGUIDE_TEST_SCREENSHOT");
        if (!screenshotPath.isEmpty())
            QVERIFY(window->grabWindow().save(screenshotPath));
        auto *quitDialog = window->findChild<QObject *>("quitDialog");
        QVERIFY(quitDialog);
        QVERIFY(!window->close());
        QTRY_VERIFY(quitDialog->property("visible").toBool());
        QVERIFY(QMetaObject::invokeMethod(quitDialog, "reject"));
        QTRY_VERIFY(!quitDialog->property("visible").toBool());
        QVERIFY(window->isVisible());

        backend.setAgent("Codex");
        QVERIFY(backend.ask("Give me a Herdr cheat sheet", {}));
        QTRY_COMPARE(backend.messages().size(), 6);
        QCOMPARE(backend.messages().last().toMap().value("body").toString(),
                 QString("For a side-by-side split, press Ctrl+Space, release, then press v."));
        QVERIFY(backend.actions().isEmpty());

        backend.setAgent("Grok");
        QVERIFY(backend.ask("How do I set up a Herdr workspace?", {}));
        QTRY_COMPARE(backend.messages().size(), 8);
        QCOMPARE(backend.messages().last().toMap().value("body").toString(),
                 QString("Start Herdr in your project folder and split a pane."));

        QVERIFY(!window->close());
        QTRY_VERIFY(quitDialog->property("visible").toBool());
        QVERIFY(QMetaObject::invokeMethod(quitDialog, "accept"));
        QTRY_VERIFY(!window->isVisible());

        qputenv("PATH", path);
    }

private:
    static void writeExecutable(const QString &path, const QByteArray &contents) {
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(contents), contents.size());
        QVERIFY(file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner
                                    | QFileDevice::ExeOwner));
    }
};

QTEST_MAIN(GuideTest)
#include "omaguide_tests.moc"
