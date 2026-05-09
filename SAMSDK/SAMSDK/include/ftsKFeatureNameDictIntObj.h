/* -*- mode: c++ -*- */
#ifndef ftsKFeatureNameDictIntObj_h
#define ftsKFeatureNameDictIntObj_h

// Forward declarations

class ftrFeatureList;
class ftrFeature;

// Begin Local Includes

#include <bdoTypes.h>
#include <cowListString.h>
#include <ftrPrimaryObjShortcut.h>
#include <omuDictIntObjInst.h>

// Class definition

class ftsKFeatureNameDictIntObj : public omuDictIntObjStrABC
{
public:

    ftsKFeatureNameDictIntObj(const omuShortcut&, const ftrPrimaryObjShortcut&);

    ~ftsKFeatureNameDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    virtual int Length() const;		// Get the length of the map

    virtual omuPrimitive* Subscript(	// get a value based on the key
        const QString& key	// i.e dictionary['key']
    ) const;

    virtual int Assign(		// assign to a key in the dictionary
        const QString& key,	// i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    );

    virtual int Remove(		// remove a key
        const QString& key	// i.e. del dictionary['key']
    );			// not allowed

    virtual cowListString Keys() const;
    virtual bool HasKey(const QString& key) const;
    virtual omuPrimitive* ChangeKey(const QString& oldName, const QString& newName);

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;
    omuPrimitive* Summary() const;

    QString CommandPath(const QString& path,
        const QString& method,
        omuArguments&) const;

private:

    const ftrFeature* ConstGetFeature(const QString& featName)const;
    ftrPrimaryObjShortcut owner;
};


#endif  // #ifdef ftsKFeatureNameDictIntObj_h