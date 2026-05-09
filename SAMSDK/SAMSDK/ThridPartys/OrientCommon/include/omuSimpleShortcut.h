/*   -*- mode: c++ -*-   */
#ifndef omuSimpleShortcut_h
#define omuSimpleShortcut_h

// Begin local includes

#include <omuShortcut.h>

// Class definition

class omuSimpleShortcutImpl : public omuShortcutImpl
{
public:
    omuSimpleShortcutImpl(const omuShortcut& sc);

    virtual ~omuSimpleShortcutImpl();

    bool InOdb() const;
    bool InModel() const;
    bool InSession() const;

    omuShortcut ParentShortcut() const { return m_parent; }

    virtual QString Name() const = 0;
    virtual QString Path() const = 0;

private:
    omuShortcut m_parent;
};

class omuSimpleShortcut : public omuShortcut
{
public:
    omuSimpleShortcut(const omuSimpleShortcutImpl& implSC)
        : omuShortcut(implSC) { }

    omuSimpleShortcut() { }

private:

};

// Terminal Shortcut

// The repr argument is used as Path
//     name can be specified but defaults to Path

class omuSimpleTermShortcutImpl : public omuSimpleShortcutImpl
{
public:
    virtual ~omuSimpleTermShortcutImpl();

    omuSimpleTermShortcutImpl(const QString& repr,
        const QString& m_name = "",
        bool inModel = false,
        bool inOdb = false,
        bool inSession = false);

    virtual omuShortcutImpl* Copy() const;

    virtual QString Name() const;
    virtual QString Path() const;

    virtual bool InModel() const { return m_inModel; }
    virtual bool InOdb() const { return m_inOdb; }
    virtual bool InSession() const { return m_inSession; }

private:
    QString m_repr;
    QString m_name;
    bool m_inModel;
    bool m_inSession;
    bool m_inOdb;
};

// Member Shortcut

// The Path is parent + . + name

class omuSimpleMemShortcutImpl : public omuSimpleShortcutImpl
{
public:
    virtual ~omuSimpleMemShortcutImpl();

    omuSimpleMemShortcutImpl(const omuShortcut& p, const QString& n);

    virtual omuShortcutImpl* Copy() const;

    virtual QString Name() const;
    virtual QString Path() const;

private:
    QString m_name;
};


// Dictionary shortcut

// The Path is parent + [ + name + ]
// If dictionary name is specified, parent + . + dictName [ + name + ]

class omuSimpleDictShortcutImpl : public omuSimpleShortcutImpl
{
public:
    virtual ~omuSimpleDictShortcutImpl();

    omuSimpleDictShortcutImpl(const omuShortcut& parent,
        const QString& key,
        QString dn = "");

    omuSimpleDictShortcutImpl(const omuShortcut& parent,
        int id,
        QString dn = "");

    virtual omuShortcutImpl* Copy() const;

    virtual QString Name() const;
    virtual QString Path() const;

private:
    QString m_key; // key and id are mutually exclusive
    int m_id;
    QString m_dictName;
};

// Sequence shortcut

// The Path is parent + [ + n + ]
// If sequence name is specified, parent + . + seqName [ + index + ]
// If hi arg is specified, parent + . + seqName [ + index + : + high + ]

class omuSimpleSeqShortcutImpl : public omuSimpleShortcutImpl
{
public:
    virtual ~omuSimpleSeqShortcutImpl();

    omuSimpleSeqShortcutImpl(const omuShortcut& p,
        int index,
        QString sn = "");

    // for repr of a slice
    omuSimpleSeqShortcutImpl(const omuShortcut& p,
        int lo, int hi);

    virtual omuShortcutImpl* Copy() const;

    virtual QString Name() const;
    virtual QString Path() const;

private:
    int m_index;
    QString m_seqName;
    int m_high;
};

#endif
