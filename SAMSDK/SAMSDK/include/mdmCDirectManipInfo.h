/* -*- mode: c++ -*- */
#ifndef mdmCDirectManipInfo_h
#define mdmCDirectManipInfo_h


// Begin local includes
#include <clsUid.h>
#include <mdmCMouseInfo.h>
#include <omuPrimTuple.h>
#include <typTypeTag.h>


// Forward Declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


// Class definition

class mdmCDirectManipInfo
{
public:
    // Constructors.
    mdmCDirectManipInfo()
        :   m_receiverId(-1), 
            m_methodId(-1), 
            m_mouseInfo(), 
            m_customData()
    {

    }
    mdmCDirectManipInfo(
        int receiverId,
        int methodId,
        const mdmCMouseInfo& mouseInfo
    )
        :   m_receiverId(receiverId), 
            m_methodId(methodId),
            m_mouseInfo(mouseInfo),
            m_customData()
    {

    }
    mdmCDirectManipInfo(
        int receiverId,
        int methodId,
        const mdmCMouseInfo& mouseInfo,
        const omuPrimTuple& customData
    )
        :   m_receiverId(receiverId), 
            m_methodId(methodId),
            m_mouseInfo(mouseInfo),
            m_customData(customData)
    {

    }

    // Destructor.
    ~mdmCDirectManipInfo() {}

    // Returns the receiver ID.
    int GetReceiverId() const { return m_receiverId; }

    // Returns the method ID.
    int GetMethodId() const { return m_methodId; }

    // Returns the embedded mouse infomation.
    const mdmCMouseInfo& GetMouseInfo() const { return m_mouseInfo; }

    // Returns the custom data.
    const omuPrimTuple& GetCustomData() const { return m_customData; }

    // Messaging interfaces.
    mdmCDirectManipInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;
    bool IsA(typTypeTag) const;

private:

    // Data members.
    int m_receiverId; // 8, 2
    int m_methodId; // 12, 3
    mdmCMouseInfo m_mouseInfo; // 16
    omuPrimTuple m_customData; // 120

    clsUid m_ClsUid;
};

#endif  // #ifdef mdmCDirectManipInfo_h