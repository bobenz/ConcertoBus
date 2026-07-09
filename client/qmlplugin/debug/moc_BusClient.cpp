/****************************************************************************
** Meta object code from reading C++ file 'BusClient.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../BusClient.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'BusClient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_BusClient_t {
    QByteArrayData data[30];
    char stringdata0[268];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_BusClient_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_BusClient_t qt_meta_stringdata_BusClient = {
    {
QT_MOC_LITERAL(0, 0, 9), // "BusClient"
QT_MOC_LITERAL(1, 10, 11), // "QML.Element"
QT_MOC_LITERAL(2, 22, 4), // "auto"
QT_MOC_LITERAL(3, 27, 11), // "hostChanged"
QT_MOC_LITERAL(4, 39, 0), // ""
QT_MOC_LITERAL(5, 40, 11), // "portChanged"
QT_MOC_LITERAL(6, 52, 11), // "launchReady"
QT_MOC_LITERAL(7, 64, 4), // "name"
QT_MOC_LITERAL(8, 69, 11), // "launchError"
QT_MOC_LITERAL(9, 81, 6), // "reason"
QT_MOC_LITERAL(10, 88, 11), // "onConnected"
QT_MOC_LITERAL(11, 100, 14), // "onDisconnected"
QT_MOC_LITERAL(12, 115, 11), // "onReadyRead"
QT_MOC_LITERAL(13, 127, 7), // "onError"
QT_MOC_LITERAL(14, 135, 28), // "QAbstractSocket::SocketError"
QT_MOC_LITERAL(15, 164, 3), // "err"
QT_MOC_LITERAL(16, 168, 12), // "connectToBus"
QT_MOC_LITERAL(17, 181, 9), // "subscribe"
QT_MOC_LITERAL(18, 191, 3), // "tag"
QT_MOC_LITERAL(19, 195, 11), // "unsubscribe"
QT_MOC_LITERAL(20, 207, 7), // "publish"
QT_MOC_LITERAL(21, 215, 2), // "to"
QT_MOC_LITERAL(22, 218, 4), // "data"
QT_MOC_LITERAL(23, 223, 9), // "injectQml"
QT_MOC_LITERAL(24, 233, 6), // "target"
QT_MOC_LITERAL(25, 240, 3), // "url"
QT_MOC_LITERAL(26, 244, 6), // "source"
QT_MOC_LITERAL(27, 251, 6), // "launch"
QT_MOC_LITERAL(28, 258, 4), // "host"
QT_MOC_LITERAL(29, 263, 4) // "port"

    },
    "BusClient\0QML.Element\0auto\0hostChanged\0"
    "\0portChanged\0launchReady\0name\0launchError\0"
    "reason\0onConnected\0onDisconnected\0"
    "onReadyRead\0onError\0QAbstractSocket::SocketError\0"
    "err\0connectToBus\0subscribe\0tag\0"
    "unsubscribe\0publish\0to\0data\0injectQml\0"
    "target\0url\0source\0launch\0host\0port"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_BusClient[] = {

 // content:
       8,       // revision
       0,       // classname
       1,   14, // classinfo
      16,   16, // methods
       2,  148, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // classinfo: key, value
       1,    2,

 // signals: name, argc, parameters, tag, flags
       3,    0,   96,    4, 0x06 /* Public */,
       5,    0,   97,    4, 0x06 /* Public */,
       6,    1,   98,    4, 0x06 /* Public */,
       8,    2,  101,    4, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      10,    0,  106,    4, 0x08 /* Private */,
      11,    0,  107,    4, 0x08 /* Private */,
      12,    0,  108,    4, 0x08 /* Private */,
      13,    1,  109,    4, 0x08 /* Private */,

 // methods: name, argc, parameters, tag, flags
      16,    0,  112,    4, 0x02 /* Public */,
      17,    1,  113,    4, 0x02 /* Public */,
      19,    1,  116,    4, 0x02 /* Public */,
      20,    2,  119,    4, 0x02 /* Public */,
      23,    4,  124,    4, 0x02 /* Public */,
      23,    3,  133,    4, 0x22 /* Public | MethodCloned */,
      23,    2,  140,    4, 0x22 /* Public | MethodCloned */,
      27,    1,  145,    4, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    7,    9,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 14,   15,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   18,
    QMetaType::Void, QMetaType::QString,   18,
    QMetaType::Void, QMetaType::QString, QMetaType::QJsonObject,   21,   22,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   24,    7,   25,   26,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,   24,    7,   25,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   24,    7,
    QMetaType::Void, QMetaType::QString,    7,

 // properties: name, type, flags
      28, QMetaType::QString, 0x00495103,
      29, QMetaType::Int, 0x00495103,

 // properties: notify_signal_id
       0,
       1,

       0        // eod
};

void BusClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<BusClient *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->hostChanged(); break;
        case 1: _t->portChanged(); break;
        case 2: _t->launchReady((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 3: _t->launchError((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 4: _t->onConnected(); break;
        case 5: _t->onDisconnected(); break;
        case 6: _t->onReadyRead(); break;
        case 7: _t->onError((*reinterpret_cast< QAbstractSocket::SocketError(*)>(_a[1]))); break;
        case 8: _t->connectToBus(); break;
        case 9: _t->subscribe((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 10: _t->unsubscribe((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 11: _t->publish((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QJsonObject(*)>(_a[2]))); break;
        case 12: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3])),(*reinterpret_cast< const QString(*)>(_a[4]))); break;
        case 13: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 14: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 15: _t->launch((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 7:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractSocket::SocketError >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (BusClient::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BusClient::hostChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (BusClient::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BusClient::portChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (BusClient::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BusClient::launchReady)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (BusClient::*)(const QString & , const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BusClient::launchError)) {
                *result = 3;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<BusClient *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->host(); break;
        case 1: *reinterpret_cast< int*>(_v) = _t->port(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<BusClient *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setHost(*reinterpret_cast< QString*>(_v)); break;
        case 1: _t->setPort(*reinterpret_cast< int*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject BusClient::staticMetaObject = { {
    QMetaObject::SuperData::link<AbstractBusClient::staticMetaObject>(),
    qt_meta_stringdata_BusClient.data,
    qt_meta_data_BusClient,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *BusClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BusClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_BusClient.stringdata0))
        return static_cast<void*>(this);
    return AbstractBusClient::qt_metacast(_clname);
}

int BusClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = AbstractBusClient::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 2;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void BusClient::hostChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void BusClient::portChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void BusClient::launchReady(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void BusClient::launchError(const QString & _t1, const QString & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
