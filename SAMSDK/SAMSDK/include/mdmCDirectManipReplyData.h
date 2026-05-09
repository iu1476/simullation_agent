/* -*- mode: c++ -*- */
#ifndef mdmCDirectManipReplyData_h
#define mdmCDirectManipReplyData_h


// Begin local includes
#include <clsUid.h>
#include <omuPrimTuple.h>
#include <typTypeTag.h>


// Forward Declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


// Class definition

class mdmCDirectManipReplyData
{
public:

    // Constructors.
    mdmCDirectManipReplyData()
        :   m_stopDispatch(false), 
            m_customData(0) 
    {

    }

    mdmCDirectManipReplyData(
        bool stopDispatch,
        const omuPrimTuple* customData
    )
        :   m_stopDispatch(stopDispatch),
            m_customData(customData)
    {

    }

    // Destructor.
    ~mdmCDirectManipReplyData() {}

    // Returns the 
    int GetStopDispatchFlag() const { return m_stopDispatch; }

    // Returns the custom data.
    const omuPrimTuple* GetCustomData() const { return m_customData; }

    // Messaging interfaces.
    mdmCDirectManipReplyData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;
    bool IsA(typTypeTag) const;

private:

    // Data members.
    bool m_stopDispatch;
    const omuPrimTuple* m_customData;

    clsUid m_ClsUid;
};

#endif  // #ifdef mdmCDirectManipReplyData_h