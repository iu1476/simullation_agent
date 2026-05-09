/*   -*- mode: c++ -*-   */
#ifndef cmdCPrereqExceptions_h
#define cmdCPrereqExceptions_h

// Begin local includes

#include <nexCommandException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

enum cmdCPrereqErrorNoEnm 
{
    cmdC_PREREQ_MDB_MISSING,
    cmdC_PREREQ_MODEL_MISSING,
    cmdC_PREREQ_SKETCH_MISSING,
    cmdC_PREREQ_PART_MISSING,
    cmdC_PREREQ_ASSEMBLY_MISSING,
    cmdC_PREREQ_NO_ASSEMBLY,
    cmdC_PREREQ_ODB_MISSING,
    cmdC_PREREQ_XYPLOT_MISSING,
    cmdC_PREREQ_PART_INST_MISSING,
    cmdC_PREREQ_CURRENT_VIEWPORT_MISSING,
    cmdC_PREREQ_BLEND_ROUND_FIRST,
    cmdC_PREREQ_BLEND_CHAMFER_FIRST,
    cmdC_PREREQ_BLEND_ORPHAN,
    cmdC_PREREQ_BLEND_ROUND_2D ,
    cmdC_PREREQ_BLEND_CHAMFER_2D,
    cmdC_PREREQ_BLEND_ROUND_AXI ,
    cmdC_PREREQ_BLEND_CHAMFER_AXI,
    cmdC_PREREQ_BLEND_ROUND_RIGID ,
    cmdC_PREREQ_BLEND_CHAMFER_RIGID,
    cmdC_PREREQ_INPUT_ERROR
};


class cmdCPrereqException : public nexCommandException
{
private:
    QString             m_Function; // 56, 7; 64, 8
    cmdCPrereqErrorNoEnm  m_ErrorNo; // 72, 18;
    QString             m_ArgStr1; // 80, 10; 88, 11
    QString             m_ArgStr2; // 96, 12; 104, 13

public:

    cmdCPrereqException(const QString &function, cmdCPrereqErrorNoEnm errorNo)
	:   m_Function(function), 
        m_ErrorNo(errorNo)
    {

    }

    cmdCPrereqException(
        const QString &function,
        cmdCPrereqErrorNoEnm errorNo,
        const QString &argStr1)
	:   m_Function(function), 
        m_ErrorNo(errorNo), 
        m_ArgStr1(argStr1)
    {

    }

    cmdCPrereqException(
        const QString &function,
        cmdCPrereqErrorNoEnm errorNo,
        const QString &argStr1,
        const QString &argStr2
    )
	:   m_Function(function), 
        m_ErrorNo(errorNo), 
        m_ArgStr1(argStr1),
        m_ArgStr2(argStr2)
    {

    }

    virtual ~cmdCPrereqException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString            Function() const { return m_Function; }
    cmdCPrereqErrorNoEnm ErrorNo() const  { return m_ErrorNo; }
    QString            ArgStr1() const  { return m_ArgStr1; }
    QString            ArgStr2() const  { return m_ArgStr2; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    cmdCPrereqException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

#endif /* cmdCPrereqExceptions_h */

