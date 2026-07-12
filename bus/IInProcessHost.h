#pragma once
#include <QString>

// Abstract seam between ProcessManager and whatever hosts in-process apps
// (one QQmlEngine per app, loaded directly inside the daemon instead of a
// spawned QProcess). Kept Core-only and dependency-free so ProcessManager
// and its unit tests don't need Qml/Gui/Quick just to link.
class IInProcessHost
{
public:
    virtual ~IInProcessHost() = default;

    virtual bool launch(const QString &name, const QString &launchQmlPath) = 0;
    virtual void kill(const QString &name) = 0;
    virtual bool isRunning(const QString &name) const = 0;
};
