/* -*- mode: c++ -*- */
#ifndef odiKElementClass_h
#define odiKElementClass_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <bmeElementClass.h>

#include <odiKModelShortcut.h>

#include <odiKElementArg.h>
#include <typTypeTag.h>

#include <clsUid.h>

//
// SECTION: Forward declarations
//
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class shpShape;

//
// SECTION: Class definition
//

class odiKElementClass : public bmeElementClass
{
    friend class odiKMesh;

public:
    virtual bmeElementClass* Copy() const;
    // Default constructor needed for object materialization
    odiKElementClass();

    virtual ~odiKElementClass();

    QString SectionName() const { return sectName; }

    bool  IsSurface() const { return  isSurface; }

    odiKElementClass(const odiKModelShortcut& modelSC,
        const odiKElementArg elClass,
        int classIndex,
        int regionIndex,
        int partIndex);

    // Copy constructor
    odiKElementClass(const odiKElementClass& elClass);

    bool IsEqual(const odiKElementClass& eClass) const;


    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    odiKElementClass(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


protected:
    // model data:

    // section definition for this element class
    QString sectName; // 352, 44; 360, 45

    // This reference is needed to obtain the odb file descriptor and the section reference
    odiKModelShortcut modelSC; // 368, 46


    // Track whether this class is a surface or not
    bool  isSurface; // 400


private:
    clsUid m_ClsUid; // 408
};

#endif // #ifndef odiKElementClass_h