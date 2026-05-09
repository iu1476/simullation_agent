/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ftsKFeatureIntObj.h
// 
// Description:
//
//    This file contains the definition of the ftsKFeatureIntObj class.
//


#ifndef ftsKFeatureIntObj_h
#define ftsKFeatureIntObj_h


//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <ftrFeatureHitRecord.h>
#include <ftrPrimaryObjShortcut.h>

// End local includes

// Forward declarations

class ftrFeature;
class ftrFeatureList;
class omuArguments;

//
// Class definition
//

class ftsKFeatureIntObj : public omuInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For features Objects
    ftsKFeatureIntObj(const ftrPrimaryObjShortcut& posc, uint feat_id);

    ~ftsKFeatureIntObj();

    ftsKFeatureIntObj(const ftsKFeatureIntObj&);

    static const char* TypeName();    // used for dynamic typing.

    // feature.***Sketch
    omuPrimitive* GetProfileSketch(void);
    omuPrimitive* GetPathSketch(void);

    // Query
    omuPrimitive* Info(void);

    // Suppress and Resume
    omuPrimitive* Suppress(void);
    omuPrimitive* Resume(void);
    omuPrimitive* IsSuppressed(void);

    // Restore
    omuPrimitive* Restore(void);

    // GetName
    omuPrimitive* GetName(void);
    omuPrimitive* GetFeatureId(void);

    // Edit
    virtual omuPrimitive* GetMember(const char* memberName) const;
    omuPrimitive* SetParameter(omuArguments&);

    //
    // return list with names of member functions
    //
    virtual cowListString MemberList() const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    uint GetId() const { return feat_id; }

    virtual QString FullRepr()const;

    virtual QString CommandPath(const QString& path,
        const QString& methodName,
        omuArguments& args) const;


    // Get Parents
    omuPrimitive* GetParents() const;

    // Get Children
    omuPrimitive* GetChildren()const;

    // Get Children
    omuPrimitive* IsOutOfDate()const;


private:

    // data
    uint feat_id;   // ID of the Set-feature this object represents
    ftrPrimaryObjShortcut owner;

    ftrFeature* feat_ptr;
    ftrFeatureList* flist;
};


#endif  // #ifdef ftsKFeatureIntObj_h