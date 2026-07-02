TEMPLATE = app
TARGET   = client
CONFIG  += c++17
QT      += core qml quick

INCLUDEPATH += ..

SOURCES += main.cpp

LIBS += -L$$OUT_PWD/../ -lConcertoBusClient

# ── Per-Qt-version deployment with windeployqt ────────────────────────────────
# Each Qt kit writes into dist/Qt<version>/debug|release/ and
# windeployqt fills in the required Qt + Quick DLLs beside client.exe.
# The custom QML plugin (imports/) and bus transport plugins (plugins/)
# are xcopy'd from the build tree into the same deploy directory.
win32 {
    CONFIG(debug, debug|release) {
        DEPLOY_DIR = $$absolute_path($$OUT_PWD/../../dist/Qt$$QT_VERSION/debug)
        WDQT_FLAG  = --debug
    } else {
        DEPLOY_DIR = $$absolute_path($$OUT_PWD/../../dist/Qt$$QT_VERSION/release)
        WDQT_FLAG  = --release
    }

    DESTDIR = $$DEPLOY_DIR

    WDQT    = $$shell_path($$[QT_INSTALL_BINS]/windeployqt.exe)
    EXE     = $$shell_path($$DEPLOY_DIR/$${TARGET}.exe)
    DDIR    = $$shell_path($$DEPLOY_DIR)
    QMLDIR  = $$shell_path($$[QT_INSTALL_QML])
    IMPORTS = $$shell_path($$OUT_PWD/../../imports)
    PLUGINS = $$shell_path($$OUT_PWD/../../plugins)

    QMAKE_PRE_LINK  = if not exist "$$DDIR" mkdir "$$DDIR"

    QMAKE_POST_LINK = \
        "$$WDQT" $$WDQT_FLAG --qmldir "$$QMLDIR" "$$EXE" & \
        if exist "$$IMPORTS" xcopy /y /s /i "$$IMPORTS" "$$DDIR\\imports\\" & \
        if exist "$$PLUGINS" xcopy /y /s /i "$$PLUGINS" "$$DDIR\\plugins\\"
} else {
    DESTDIR = $$OUT_PWD/../..
}
