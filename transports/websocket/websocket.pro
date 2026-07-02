TEMPLATE = lib
TARGET   = WebSocketTransport
CONFIG  += plugin c++17
QT      += core websockets
DESTDIR  = $$OUT_PWD/../../plugins

INCLUDEPATH += ../../bus

HEADERS += ../../bus/IBusTransport.h WebSocketTransport.h
SOURCES += ../../bus/IBusTransport.cpp WebSocketTransport.cpp

OTHER_FILES += WebSocketTransport.json
