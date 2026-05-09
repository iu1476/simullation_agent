/* -*- mode: c++ -*- */
#ifndef brpRefPtDictIntObj_h
#define brpRefPtDictIntObj_h

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>
#include <omuVarrayPtr.h>
#include <ftrPrimaryObjShortcut.h>
#include <cowListInt.h>

// End Local Includes

//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class ftrEvaluatedRep;
class gslPoint;

//
// Class definition
//

class brpRefPtDictIntObj : public omuDictIntObjIntABC
{
public:
    // Constructors, Destructor
    brpRefPtDictIntObj(const omuShortcut&,
        const ftrPrimaryObjShortcut&, int instId);

    ~brpRefPtDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;         // Get the length of the map

    const ftrEvaluatedRep* ConstEvalRep() const;

    omuPrimitive* Subscript(   // get a value based on the key
        const int& key        // i.e dictionary['key']
    ) const;

    int Assign(                 // assign to a key in the dictionary
        const int& key,       // i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    );

    int Remove(                 // remove a key
        const int& key        // i.e. del dictionary['key']
    );                      // not allowed

// Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);
    cowListInt Keys() const;

    //  nedded to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

    void GetRefPointIntObjs(omuVarrayPtr& intObjArray)const;

    omuPrimitive* ContainPoint(omuArguments& args)const;
    bool GetPoint(omuArguments& point_tuple, gslPoint& point) const;

private:

    void GetRefPointIds(cowListInt& ids)const;

    ftrPrimaryObjShortcut _owner;
    int _instId;
};


#endif  // #ifdef brpRefPtDictIntObj_h