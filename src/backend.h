#pragma once

#include <QObject>
#include <QProcess>
#include <QMap>
#include <QTemporaryDir>
#include <QTimer>
#include <QVariantList>
#include <QUrl>

class Backend : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList messages READ messages NOTIFY changed)
    Q_PROPERTY(QStringList actions READ actions NOTIFY changed)
    Q_PROPERTY(QString status READ status NOTIFY changed)
    Q_PROPERTY(QUrl attachment READ attachment NOTIFY changed)
    Q_PROPERTY(bool busy READ busy NOTIFY changed)
    Q_PROPERTY(bool replying READ replying NOTIFY changed)
    Q_PROPERTY(QStringList agents READ agents CONSTANT)
    Q_PROPERTY(QString agent READ agent WRITE setAgent NOTIFY changed)
    Q_PROPERTY(bool acceptsImages READ acceptsImages NOTIFY changed)
    Q_PROPERTY(bool recording READ recording NOTIFY changed)

public:
    explicit Backend(QObject *parent = nullptr);
    ~Backend() override;

    QVariantList messages() const { return conversation; }
    QStringList actions() const { return availableActions; }
    QString status() const { return notice; }
    QUrl attachment() const;
    bool busy() const { return operation != Idle; }
    bool replying() const { return operation == Bindings || operation == Answer; }
    QStringList agents() const;
    QString agent() const { return selectedAgent; }
    void setAgent(const QString &name);
    bool acceptsImages() const { return selectedAgent == "Codex"; }
    bool recording() const { return listening; }

    Q_INVOKABLE bool ask(const QString &question, const QString &snippet);
    Q_INVOKABLE void capture();
    Q_INVOKABLE void removeAttachment();
    Q_INVOKABLE void dictate();
    Q_INVOKABLE void clear();
    Q_INVOKABLE void cancel();
    Q_INVOKABLE void runAction(int index);

    static QString matchingBindings(const QString &question, const QString &bindings);

signals:
    void changed();
    void focusComposer();

private:
    enum Operation { Idle, Bindings, Answer, SelectRegion, Screenshot, StartVoice, StopVoice, DesktopAction };
    void run(Operation next, const QString &program, const QStringList &args, int timeout,
             const QByteArray &input = {});
    void finished(bool success, const QString &output, const QString &error);
    void answer(const QString &bindings);
    void addMessage(const QString &role, const QString &body);
    QString imagePath() const;

    QTemporaryDir scratch;
    QProcess process;
    QTimer deadline;
    Operation operation = Idle;
    QVariantList conversation;
    QMap<QString, QString> agentPrograms;
    QString selectedAgent;
    QString grokPromptPath;
    QString notice;
    QString transcript;
    QString questionText;
    QString liveBindings;
    QStringList availableActions;
    QString snippetText;
    bool attached = false;
    bool listening = false;
    bool cancelled = false;
};
