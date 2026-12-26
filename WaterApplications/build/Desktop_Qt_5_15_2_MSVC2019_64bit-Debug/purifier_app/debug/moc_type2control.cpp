/****************************************************************************
** Meta object code from reading C++ file 'type2control.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../purifier_app/type2control.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'type2control.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_type2Control_t {
    QByteArrayData data[10];
    char stringdata0[146];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_type2Control_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_type2Control_t qt_meta_stringdata_type2Control = {
    {
QT_MOC_LITERAL(0, 0, 12), // "type2Control"
QT_MOC_LITERAL(1, 13, 15), // "t2StatusChanged"
QT_MOC_LITERAL(2, 29, 0), // ""
QT_MOC_LITERAL(3, 30, 15), // "t2TimingChanged"
QT_MOC_LITERAL(4, 46, 20), // "recirculationChanged"
QT_MOC_LITERAL(5, 67, 22), // "systemRecirculation_on"
QT_MOC_LITERAL(6, 90, 23), // "systemRecirculation_off"
QT_MOC_LITERAL(7, 114, 8), // "t2Status"
QT_MOC_LITERAL(8, 123, 8), // "t2Timing"
QT_MOC_LITERAL(9, 132, 13) // "recirculation"

    },
    "type2Control\0t2StatusChanged\0\0"
    "t2TimingChanged\0recirculationChanged\0"
    "systemRecirculation_on\0systemRecirculation_off\0"
    "t2Status\0t2Timing\0recirculation"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_type2Control[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       3,   44, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x06 /* Public */,
       3,    0,   40,    2, 0x06 /* Public */,
       4,    0,   41,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,   42,    2, 0x0a /* Public */,
       6,    0,   43,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       7, QMetaType::QString, 0x00495103,
       8, QMetaType::QString, 0x00495103,
       9, QMetaType::QString, 0x00495103,

 // properties: notify_signal_id
       0,
       1,
       2,

       0        // eod
};

void type2Control::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<type2Control *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->t2StatusChanged(); break;
        case 1: _t->t2TimingChanged(); break;
        case 2: _t->recirculationChanged(); break;
        case 3: _t->systemRecirculation_on(); break;
        case 4: _t->systemRecirculation_off(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (type2Control::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&type2Control::t2StatusChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (type2Control::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&type2Control::t2TimingChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (type2Control::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&type2Control::recirculationChanged)) {
                *result = 2;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<type2Control *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->t2Status(); break;
        case 1: *reinterpret_cast< QString*>(_v) = _t->t2Timing(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->recirculation(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<type2Control *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setT2Status(*reinterpret_cast< QString*>(_v)); break;
        case 1: _t->setT2Timing(*reinterpret_cast< QString*>(_v)); break;
        case 2: _t->setRecirculation(*reinterpret_cast< QString*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject type2Control::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_type2Control.data,
    qt_meta_data_type2Control,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *type2Control::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *type2Control::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_type2Control.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int type2Control::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 3;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 3;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void type2Control::t2StatusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void type2Control::t2TimingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void type2Control::recirculationChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
