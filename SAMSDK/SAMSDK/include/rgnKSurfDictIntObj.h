/* -*- mode: c++ -*- */
#ifndef rgnKSurfDictIntObj_h
#define rgnKSurfDictIntObj_h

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

class rgnKSurfDictIntObj : public omuDictIntObjStrABC
{
public:

    // Constructors, Destructor
    rgnKSurfDictIntObj(const omuShortcut& bsc,
        const ftrPrimaryObjShortcut&);

    rgnKSurfDictIntObj(const omuShortcut& bsc,
        const ftrPrimaryObjShortcut&, // accessor
        int instId,
        QString partName);

    ~rgnKSurfDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;         // Get the length of the map

    omuPrimitive* Subscript(   // get a value based on the key
        const QString& key   // i.e dictionary['key']
    ) const;

    int Assign(                 // assign to a key in the dictionary
        const QString& key,  // i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    );

    int Remove(                 // remove a key
        const QString& key   // i.e. del dictionary['key']
    );                      // not allowed

// Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);

    virtual omuPrimitive* ChangeKey(const QString& oldName,
        const QString& newName);

    // To support queries 
    virtual cowListString Keys() const;
    virtual omuPrimitive* Summary() const;
    virtual omuPrimitive* SummaryRow(const QString& key, int&) const;
    virtual bool ProcessDeltaQuery() const;


    //  nedded to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual QString CommandPath(const QString& path,
        const QString& method,
        omuArguments&) const;

private:

    cowListInt GetIds(const ftrFeatureList&) const;
    const rgnFSet* GetSurface(const ftrPrimaryObject& po, const QString& name)const;

    // Accessor Identifiers
    ftrPrimaryObjShortcut accessor; // 584, 73 owner part assembly object
    int _instId; // 608, 152
    QString _inst_part_name; // 616, 77; 624, 78
};


#endif  // #ifdef rgnKSurfDictIntObj_h