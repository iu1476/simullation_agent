/* -*- mode: c++ -*- */
#ifndef kcoKConstraintContainerIntObj_h
#define kcoKConstraintContainerIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kcoKConstraintContainerIntObj.h
//
// Description: Constraint container interface object class.
//

// Includes

// Begin Local Includes

#include <kcoKConstraintReposIntObjImpl.h>
#include <kcoKConstraintShortcut.h>

// Forward declarations 

// Class definition

class kcoKConstraintContainerIntObj : public kcoKConstraintReposIntObjImpl
{
public:
    kcoKConstraintContainerIntObj(const kcoKConstraintContainerInModelShortcut&);
    virtual ~kcoKConstraintContainerIntObj(){}

    virtual omuPrimitive* Copy() const;

    virtual void ChangeKeyHook(basMdb& mdb, const QString& from, const QString& to);
    virtual void RemoveHook(basMdb& mdb, const QString& key);    

};

#endif  // #ifdef kcoKConstraintContainerIntObj_h


