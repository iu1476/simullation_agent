/* -*- mode: c++ -*- */
#ifndef rgnKAllSurfDictIntObj_h
#define rgnKAllSurfDictIntObj_h

//
// Begin Local Includes
//
#include <cowListInt.h>
#include <ftrPrimaryObjShortcut.h>
#include <omuDictIntObjInst.h>

// End Local Includes

//
// Forward Declarations
//

class ftrFeatureList;
class omuPrimitive;
class omuArguments;
class rgnFSet;

//
// Class definition
//

class rgnKAllSurfDictIntObj : public omuDictIntObjStrABC
{
public:

    // Constructors, Destructor
    rgnKAllSurfDictIntObj(const omuShortcut&,
        const ftrPrimaryObjShortcut&,
        bool internal = false);

    ~rgnKAllSurfDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;         // Get the length of the map

    // To support queries 
    virtual cowListString Keys() const;
    virtual omuPrimitive* Summary() const;
    virtual omuPrimitive* SummaryRow(const QString& name, int& idx) const;
    virtual bool ProcessDeltaQuery() const;

    //  nedded to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;



    omuPrimitive* Subscript(   // get a value based on the key
        const QString& key   // i.e dictionary['key']
    ) const;

    int Assign(                 // assign to a key in the dictionary
        const QString& key,  // i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    ) {
        return 0;
    }

    int Remove(                 // remove a key
        const QString& key   // i.e. del dictionary['key']
    );                      // not allowed

// Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);

    virtual omuPrimitive* ChangeKey(const QString& oldName,
        const QString& newName);

private:

    const rgnFSet* GetSurface(const QString& name) const;

    cowListInt GetIds(const ftrFeatureList&) const;

    // Owner Identifiers
    ftrPrimaryObjShortcut accessor; // owner part or assembly object
    int _instId;
    bool internal;
};


#endif  // #ifdef rgnKAllSurfDictIntObj_h