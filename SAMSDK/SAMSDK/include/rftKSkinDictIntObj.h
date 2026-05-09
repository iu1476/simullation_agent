/* -*- mode: c++ -*- */
#ifndef rftKSkinDictIntObj_h
#define rftKSkinDictIntObj_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: rftKSkinDictIntObj.h
// 
// Description:
//
//    Skin dictionary object.
//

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

class rftKSkinDictIntObj : public omuDictIntObjStrABC
{
public:

    // Constructors, Destructor
    rftKSkinDictIntObj(const omuShortcut& bsc,
        const ftrPrimaryObjShortcut&);

    rftKSkinDictIntObj(const omuShortcut& bsc,
        const ftrPrimaryObjShortcut&, // accessor
        int instId,
        QString partName);

    ~rftKSkinDictIntObj();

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
    virtual bool HasKey(const QString& key) const;

    //  nedded to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual QString CommandPath(const QString& path,
        const QString& method,
        omuArguments& args) const;

private:

    const rgnFSet* GetSkin(const ftrPrimaryObject& po,
        const QString& name,
        int& instId)const;

    QString GetSetName(const QString& skinName) const;

    // Accessor Identifiers
    ftrPrimaryObjShortcut accessor; // owner part assembly object
    int _instId; // 608
    QString _inst_part_name; // 616

};

#endif //#ifdef rftKSkinDictIntObj_h