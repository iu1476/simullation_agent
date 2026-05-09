/* -*- mode: c++ -*- */
#ifndef asoKPartInstDictIntObj_h
#define asoKPartInstDictIntObj_h

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>
#include <bdoTypes.h>
#include <QString>
#include <ftrPrimaryObjShortcut.h>

// End Local Includes

//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class asoKAssembly;

//
// Class definition
//

class asoKPartInstDictIntObj : public omuDictIntObjStrABC
{
public:

    // Constructors, Destructor
    asoKPartInstDictIntObj(const omuShortcut& bsc, const ftrPrimaryObjShortcut&, const QString& modelName);
    ~asoKPartInstDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;
    virtual cowList<QString> Keys() const; // list of instances

    omuPrimitive* Subscript(   // get a value based on the key
        const QString& key   // i.e dictionary['key']
    ) const;

    int Assign(                 // assign to a key in the dictionary
        const QString& key,  // i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    );

    int Remove(                 // remove a key
        const QString& key   // i.e. del dictionary['key']
    );

    QString CommandPath(
        const QString& path,
        const QString& method,
        omuArguments&) const;


    virtual omuPrimitive* ChangeKey(const QString&, const QString&);
    virtual bool HasKey(const QString&) const;

    // Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);


    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

private:
    // Owner Identifiers
    QString _modelName;
    ftrPrimaryObjShortcut _primaryObjShortcut;

    const asoKAssembly& ConstGetAssembly() const;

};

#endif  // #ifdef asoK_PartInstDictIntObj_h
