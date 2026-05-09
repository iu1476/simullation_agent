/* -*- mode: c++ -*- */
#ifndef ftsKFeatureDictIntObj_h
#define ftsKFeatureDictIntObj_h

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>
#include <ftrPrimaryObjShortcut.h>
#include <cowListInt.h>

// End Local Includes

//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class ftrFeatureList;

//
// Class definition
//

class ftsKFeatureDictIntObj : public omuDictIntObjIntABC
{
public:
    // Constructors, Destructor
    ftsKFeatureDictIntObj(const omuShortcut&, const ftrPrimaryObjShortcut&);

    ~ftsKFeatureDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive* Subscript(	// get a value based on the key
        const int& key	// i.e dictionary['key']
    ) const;

    int Assign(			// assign to a key in the dictionary
        const int& key,	// i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    );

    int Remove(			// remove a key
        const int& key	// i.e. del dictionary['key']
    );			// not allowed

    // Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);
    cowListInt Keys() const;
    virtual omuPrimitive* Summary() const;

    //  nedded to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

private:

    ftrPrimaryObjShortcut owner;
};


#endif  // #ifdef ftsKFeatureDictIntObj_h