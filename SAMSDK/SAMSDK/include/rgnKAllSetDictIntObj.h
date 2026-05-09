/* -*- mode: c++ -*- */
#ifndef rgnKAllSetDictIntObj_h
#define rgnKAllSetDictIntObj_h

//
// Begin Local Includes
//
#include <cowListInt.h>
#include <cow2DArrayString.h>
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

class rgnKAllSetDictIntObj : public omuDictIntObjStrABC
{
public:

    // Constructors, Destructor
    rgnKAllSetDictIntObj(const omuShortcut& bsc,
        const ftrPrimaryObjShortcut&,
        bool internal = false);

    ~rgnKAllSetDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;         // Get the length of the map

    // To support queries 
    virtual cowListString Keys() const;
    virtual omuPrimitive* Summary() const;
    virtual omuPrimitive* SummaryRow(const QString& name, int& idx) const;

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
    ) {
        return 0;
    }                   // not allowed

// Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);

    virtual omuPrimitive* ChangeKey(const QString& oldName, const QString& newName) 
    {
        return NULL;
    }
    virtual bool ProcessDeltaQuery() const;
private:

    cowListInt GetIds(const ftrFeatureList&) const;

    void GetRowContents(cow2DArrayString& row,
        int i,
        const QString& setName,
        const rgnFSet* set)const;



    // Owner Identifiers
    ftrPrimaryObjShortcut accessor; // owner part or assembly object
    int _instId;
    bool internal;
};


#endif  // #ifdef rgnKAllSetDictIntObj_h