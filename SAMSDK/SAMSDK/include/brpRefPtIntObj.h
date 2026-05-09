/* -*- mode: c++ -*- */
#ifndef brpRefPtIntObj_h
#define brpRefPtIntObj_h


//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <brpRefHitRecord.h>
#include <ftrPrimaryObjShortcut.h>

// End local includes

class ftrFeatureList;

//
// Class definition
//

class brpRefPtIntObj : public omuInterfaceObj
{
  public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    brpRefPtIntObj(const ftrPrimaryObjShortcut& po,
			  const brpRefHitRecord& rec);        

    ~brpRefPtIntObj();

    brpRefPtIntObj(const brpRefPtIntObj&);
    
    // Equality operator
    brpRefPtIntObj& operator=(const brpRefPtIntObj&);

    static const char *TypeName();    // used for dynamic typing.

    ///////////////////////////////////////////////////////////////
    // Query
    const brpRefHitRecord& Record() const { return record; }
    const ftrPrimaryObjShortcut& Owner() const { return owner; } 

    const ftrFeatureList& ConstGetFeatureList() const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

    virtual QString Repr() const;
    virtual QString FullRepr() const;

private:

    ftrPrimaryObjShortcut owner; // owner part or assembly object
    brpRefHitRecord record;
};


#endif  // #ifdef brpRefPtIntObj_h
