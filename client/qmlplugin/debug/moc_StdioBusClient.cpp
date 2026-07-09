/****************************************************************************
** Meta object code from reading C++ file 'StdioBusClient.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../StdioBusClient.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'StdioBusClient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_StdioBusClient_t {
    QByteArrayData data[19];
    char stringdata0[145];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_StdioBusClient_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_StdioBusClient_t qt_meta_stringdata_StdioBusClient = {
    {
QT_MOC_LITERAL(0, 0, 14), // "StdioBusClient"
QT_MOC_LITERAL(1, 15, 11), // "QML.Element"
QT_MOC_LITERAL(2, 27, 4), // "auto"
QT_MOC_LITERAL(3, 32, 11), // "processLine"
QT_MOC_LITERAL(4, 44, 0), // ""
QT_MOC_LITERAL(5, 45, 4), // "line"
QT_MOC_LITERAL(6, 50, 12), // "connectToBus"
QT_MOC_LITERAL(7, 63, 9), // "subscribe"
QT_MOC_LITERAL(8, 73, 3), // "tag"
QT_MOC_LITERAL(9, 77, 11), // "unsubscribe"
QT_MOC_LITERAL(10, 89, 7), // "publish"
QT_MOC_LITERAL(11, 97, 2), // "to"
QT_MOC_LITERAL(12, 100, 4), // "data"
QT_MOC_LITERAL(13, 105, 6), // "launch"
QT_MOC_LITERAL(14, 112, 4), // "name"
QT_MOC_LITERAL(15, 117, 9), // "injectQml"
QT_MOC_LITERAL(16, 127, 6), // "target"
QT_MOC_LITERAL(17, 134, 3), // "url"
QT_MOC_LITERAL(18, 138, 6) // "source"

    },
    "StdioBusClient\0QML.Element\0auto\0"
    "processLine\0\0line\0connectToBus\0subscribe\0"
    "tag\0unsubscribe\0publish\0to\0data\0launch\0"
    "name\0injectQml\0target\0url\0source"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_StdioBusClient[] = {

 // content:
       8,       // revision
       0,       // classname
       1,   14, // classinfo
       9,   16, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // classinfo: key, value
       1,    2,

 // slots: name, argc, parameters, tag, flags
       3,    1,   61,    4, 0x08 /* Private */,

 // methods: name, argc, parameters, tag, flags
       6,    0,   64,    4, 0x02 /* Public */,
       7,    1,   65,    4, 0x02 /* Public */,
       9,    1,   68,    4, 0x02 /* Public */,
      10,    2,   71,    4, 0x02 /* Public */,
      13,    1,   76,    4, 0x02 /* Public */,
      15,    4,   79,    4, 0x02 /* Public */,
      15,    3,   88,    4, 0x22 /* Public | MethodCloned */,
      15,    2,   95,    4, 0x22 /* Public | MethodCloned */,

 // slots: parameters
    QMetaType::Void, QMetaType::QByteArray,    5,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void, QMetaType::QString, QMetaType::QJsonObject,   11,   12,
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   16,   14,   17,   18,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,   16,   14,   17,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   16,   14,

       0        // eod
};

void StdioBusClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<StdioBusClient *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->processLine((*reinterpret_cast< const QByteArray(*)>(_a[1]))); break;
        case 1: _t->connectToBus(); break;
        case 2: _t->subscribe((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 3: _t->unsubscribe((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 4: _t->publish((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QJsonObject(*)>(_a[2]))); break;
        case 5: _t->launch((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 6: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3])),(*reinterpret_cast< const QString(*)>(_a[4]))); break;
        case 7: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 8: _t->injectQml((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject StdioBusClient::staticMetaObject = { {
    QMetaObject::SuperData::link<AbstractBusClient::staticMetaObject>(),
    qt_meta_stringdata_StdioBusClient.data,
    qt_meta_data_StdioBusClient,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *StdioBusClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *StdioBusClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_StdioBusClient.stringdata0))
        return static_cast<void*>(this);
    return AbstractBusClient::qt_metacast(_clname);
}

int StdioBusClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = AbstractBusClient::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
