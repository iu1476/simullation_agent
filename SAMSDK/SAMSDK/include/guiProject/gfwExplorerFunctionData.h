/* -*- mode: c++ -*- */
#ifndef gfwExplorerFunctionData_h
#define gfwExplorerFunctionData_h

// Begin local includes
#include <cowList.h>
#include <QObject>
#include <QString>

///////////////////////////////////////////////////////////////////////////

class gfwExplorerFunctionData;

COWLIST_DECL(gfwExplorerFunctionData, gfwListExplorerFunctionDataBase);

// This class is a list of explorer function data.
class gfwListExplorerFunctionData : private gfwListExplorerFunctionDataBase
{
public:
    int Size() const 
    {
        return gfwListExplorerFunctionDataBase::Length();
    }

    const gfwExplorerFunctionData& ConstGet(int i) const 
    {
        return gfwListExplorerFunctionDataBase::ConstGet(i);
    }

    gfwListExplorerFunctionData& Append(
        uint func,
        const QString& nm = QString(),
        const char* anm = "",
        QObject* tgt = NULL);

    gfwListExplorerFunctionData& Append(
        uint func,
        const QString& nm,
        const char* anm,
        const gfwListExplorerFunctionData& nested);
};


///////////////////////////////////////////////////////////////////////////

// Enumerations for explorer function options.
enum gfwExplorerFunctionEnm
{
    EXPLORER_SEPARATOR = 0x00010000,       // show as a separator
    EXPLORER_NESTED = 0x00020000,       // show as a cascade
    EXPLORER_PRIMARY_MODULE = 0x00040000,       // activate in the primary module only
    EXPLORER_ANY_MODULE = 0x00080000,       // activate in any module
    EXPLORER_IGNORE = 0x00100000,       // ignore this function
    EXPLORER_OPTIONS_MASK = 0xFFFF0000,
    EXPLORER_FUNCTION_MASK = 0x0000FFFF
};

/// This class contains initialization data for GUI items invoking
/// management functions.
class gfwExplorerFunctionData
{
public:
    QString name;		     ///< User-readable function name.
    QString aliasName;              ///< Widget alias name.

    gfwExplorerFunctionData(uint func = 0,
        const QString& nm = QString(),
        const char* anm = "",
        QObject* tgt = NULL)
        :m_id(func), name(nm), aliasName(anm), m_target(tgt) {}

    gfwExplorerFunctionData(uint func, const QString& nm, const char* anm,
        const gfwListExplorerFunctionData& nested)
        :   m_id(func), name(nm), aliasName(anm), m_target(NULL), m_nested(nested) {}

    // For validity testing
    operator const void* () const { return m_id ? this : NULL; }

    uint function() const { return m_id & EXPLORER_FUNCTION_MASK; }
    uint options() const { return m_id & EXPLORER_OPTIONS_MASK; }

    void setOptions(uint opts) { m_id = opts | options(); }

    const gfwListExplorerFunctionData& nested() const { return m_nested; }
    QObject* target() const { return m_target; }

private:
    uint m_id;                                ///< Function ID.
    gfwListExplorerFunctionData m_nested;      ///< Nested functions.
    QObject* m_target;                         ///< Target for function.
};

#endif   // #ifdef gfwExplorerFunctionData_h