/*   -*- mode: c++ -*-   */
#ifndef cmdCCnvExceptions_h
#define cmdCCnvExceptions_h

// Begin local includes

#include <nexCommandException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

enum cmdCCnvErrorNoEnm {
    cmdC_CNV_DELETE_CURRENT_VIEW,
    cmdC_CNV_INVALID_PATH,
    cmdC_CNV_EMPTY_SEQUENCE,
    cmdC_CNV_EMPTY_STRING,
    cmdC_CNV_UNKNOWN_FORMAT,
    cmdC_CNV_MAGNIFY_RANGE,
    cmdC_CNV_INVALID_DIRECTION,
    cmdC_CNV_PRECISE_VIEW,
    cmdC_CNV_ZERO_ONE_RANGE,
    cmdC_CNV_INVALID_CANNED_INDEX,
    cmdC_CNV_INVALID_VIEW,
    cmdC_CNV_ZERO_UP_VECTOR,
    cmdC_CNV_ZERO_VIEW_VECTOR,
    cmdC_CNV_POS_IS_TARGET,
    cmdC_CNV_UP_VIEW_EQUAL,
    cmdC_CNV_UNKNOWN_OBJECT,
    cmdC_CNV_INVALID_BORDER_VALUE,
    cmdC_CNV_INVALID_GEOMETRY,
    cmdC_CNV_UP_VIEW_PARALLEL,
    cmdC_CNV_LAYER_PERSPECTIVE,
    cmdC_CNV_FOV_CONSTRAINED,
    cmdC_CNV_FOV_ON_PARALLEL,
    cmdC_CNV_FOV_RANGE,
    cmdC_CNV_PRINTER_ERROR,
    cmdC_CNV_MIXED_VIEW_TYPES
};


class cmdCCnvException : public nexCommandException
{
private:
    QString             m_Function; // 56, 7; 64, 8
    cmdCCnvErrorNoEnm  m_ErrorNo; // 72, 18
    QString             m_ArgStr1; // 80, 10; 88, 11
    QString             m_ArgStr2; // 96, 12; 104, 13

public:

    cmdCCnvException(const QString& function, cmdCCnvErrorNoEnm errorNo)
        : m_Function(function), m_ErrorNo(errorNo)
    { }

    cmdCCnvException(const QString& function, cmdCCnvErrorNoEnm errorNo,
        const QString& argStr1)
        : m_Function(function), m_ErrorNo(errorNo), m_ArgStr1(argStr1)
    { }

    cmdCCnvException(const QString& function,
        cmdCCnvErrorNoEnm errorNo,
        const QString& argStr1,
        const QString& argStr2)
        : m_Function(function), m_ErrorNo(errorNo),
        m_ArgStr1(argStr1), m_ArgStr2(argStr2)
    { }

    virtual ~cmdCCnvException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCCnvErrorNoEnm ErrorNo() const { return m_ErrorNo; }
    QString         ArgStr1() const { return m_ArgStr1; }
    QString         ArgStr2() const { return m_ArgStr2; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCCnvException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* cmdCCnvExceptions_h */