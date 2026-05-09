/* -*- mode: c++ -*- */
#ifndef odiKNodeData_h
#define odiKNodeData_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <bmeNodeData.h>
#include <odiKModelShortcut.h>
#include <typTypeTag.h>
#include <clsUid.h>

//
// SECTION: Forward declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// SECTION: Class definition
//

class odiKNodeData : public bmeNodeData
{
public:
    odiKNodeData(const odiKModelShortcut& modelSC,
        uint  pIndex,
        int nDim = 3);
    odiKNodeData(const odiKNodeData&);

    // Default constructor needed for object materialization
    odiKNodeData();

    virtual ~odiKNodeData();

    virtual bmeNodeData* Copy() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    odiKNodeData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    // This reference is needed to obtain the odb file descriptor
    odiKModelShortcut modelSC; // 232, 29

    uint partIndex; // 264, 66

    // Operators -- hidden
    odiKNodeData& operator=(const odiKNodeData&);

    clsUid m_ClsUid;
};

#endif  // #ifdef odiKNodeData_h