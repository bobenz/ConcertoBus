/****************************************************************************
** Meta object code from reading C++ file 'AbstractBusClient.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../AbstractBusClient.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AbstractBusClient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AbstractBusClient_t {
    QByteArrayData data[23];
    char stringdata0[215];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AbstractBusClient_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AbstractBusClient_t qt_meta_stringdata_AbstractBusClient = {
    {
QT_MOC_LITERAL(0, 0, 17), // "AbstractBusClient"
QT_MOC_LITERAL(1, 18, 11), // "nameChanged"
QT_MOC_LITERAL(2, 30, 0), // ""
QT_MOC_LITERAL(3, 31, 16), // "connectedChanged"
QT_MOC_LITERAL(4, 48, 15), // "messageReceived"
QT_MOC_LITERAL(5, 64, 3), // "tag"
QT_MOC_LITERAL(6, 68, 6), // "sender"
QT_MOC_LITERAL(7, 75, 4), // "data"
QT_MOC_LITERAL(8, 80, 13), // "errorOccurred"
QT_MOC_LITERAL(9, 94, 5), // "error"
QT_MOC_LITERAL(10, 100, 18), // "injectionRequested"
QT_MOC_LITERAL(11, 119, 4), // "name"
QT_MOC_LITERAL(12, 124, 3), // "url"
QT_MOC_LITERAL(13, 128, 6), // "source"
QT_MOC_LITERAL(14, 135, 12), // "connectToBus"
QT_MOC_LITERAL(15, 148, 9), // "subscribe"
QT_MOC_LITERAL(16, 158, 11), // "unsubscribe"
QT_MOC_LITERAL(17, 170, 7), // "publish"
QT_MOC_LITERAL(18, 178, 2), // "to"
QT_MOC_LITERAL(19, 181, 6), // "launch"
QT_MOC_LITERAL(20, 188, 9), // "injectQml"
QT_MOC_LITERAL(21, 198, 6), // "target"
QT_MOC_LITERAL(22, 205, 9) // "connected"

    },
    "AbstractBusClient\0nameChanged\0\0"
    "connectedChanged\0messageReceived\0tag\0"
    "sender\0data\0errorOccurred\0error\0"
    "injectionRequested\0name\0url\0source\0"
    "connectToBus\0subscribe\0unsubscribe\0"
    "publish\0to\0launch\0injectQml\0target\0"
    "connected"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AbstractBusClient[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       2,  134, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   79,    2, 0x06 /* Public */,
       3,    0,   80,    2, 0x06 /* Public */,
       4,    3,   81,    2, 0x06 /* Public */,
       8,    1,   88,    2, 0x06 /* Public */,
      10,    3,   91,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
      14,    0,   98,    2, 0x02 /* Public */,
      15,    1,   99,    2, 0x02 /* Public */,
      16,    1,  102,    2, 0x02 /* Public */,
      17,    2,  105,    2, 0x02 /* Public */,
      19,    1,  110,    2, 0x02 /* Public */,
      20,    4,  113,    2, 0x02 /* Public */,
      20,    3,  122,    2, 0x22 /* Public | MethodCloned */,
      20,    2,  129,    2, 0x22 /* Public | MethodCloned */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QJsonObject,    5,    6,    7,
    QMetaType::Void, QMetaType::QString,    9,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,   11,   12,   13,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::QString, QMetaType::QJsonObject,   18,    7,
    QMetaType::Void, QMetaType::QString,   11,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   21,   11,   12,   13,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,   21,   11,   12,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   21,   11,

 // properties: name, type, flags
      11, QMetaType::QString, 0x00495103,
      22, QMetaType::Bool, 0x00495001,

 // properties: notify_signal_id
       0,
       1,

       0        // eod
};

void AbstractBusClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<AbstractBusClient *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->nameChanged(); break;
        case 1: _t->connectedChanged(); break;
        case 2: _t->messageReceived((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QJsonObject(*)>(_a[3]))); break;
        case 3: _t->errorOccurred((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 4: _t->injectionRequested((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 5: _t->connectToBus(); break;
        case 6: _t->subscribe((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 7: _t->unsubscribe((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 8: _t->publish((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QJsonObject(*)>(_a[2]))); break;
        case 9: _t->launch((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 10: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3])),(*reinterpret_cast< const QString(*)>(_a[4]))); break;
        case 11: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 12: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (AbstractBusClient::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AbstractBusClient::nameChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (AbstractBusClient::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AbstractBusClient::connectedChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (AbstractBusClient::*)(const QString & , const QString & , const QJsonObject & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AbstractBusClient::messageReceived)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (AbstractBusClient::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AbstractBusClient::errorOccurred)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (AbstractBusClient::*)(const QString & , const QString & , const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AbstractBusClient::injectionRequested)) {
                *result = 4;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<AbstractBusClient *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->name(); break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->isConnected(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<AbstractBusClient *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setName(*reinterpret_cast< QString*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject AbstractBusClient::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_AbstractBusClient.data,
    qt_meta_data_AbstractBusClient,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *AbstractBusClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AbstractBusClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AbstractBusClient.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int AbstractBusClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 13;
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
void AbstractBusClient::nameChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AbstractBusClient::connectedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AbstractBusClient::messageReceived(const QString & _t1, const QString & _t2, const QJsonObject & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void AbstractBusClient::errorOccurred(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void AbstractBusClient::injectionRequested(const QString & _t1, const QString & _t2, const QString & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
