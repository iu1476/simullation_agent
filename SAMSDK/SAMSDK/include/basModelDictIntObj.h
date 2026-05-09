/* -*- mode: c++ -*- */
#ifndef basModelDictIntObj_h
#define basModelDictIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_ModelDictIntObj
// 
// Description:
//    Defines an Interface Object that supports sketch.geom[4]
//

// Begin Local Includes


#include <omuDictIntObjInst.h>

// Forward Declarations

class omuPrimitive;
class omuArguments;

// Class definition

class basModelDictIntObj : public omuDictIntObjStrABC
{
public:

    basModelDictIntObj();
    ~basModelDictIntObj();

    static const char* TypeName();    // used for dynamic typing.
    virtual QString FullRepr() const { return "mdb.models"; }

    //
    // Mapping (dictionary) Interface
    //
    virtual int Length() const;		// Get the length of the map

    virtual cowListString Keys() const;

    virtual omuPrimitive* Subscript(	// get a value based on the key
        const QString& key	// i.e dictionary['key']
    ) const;

    virtual int Assign(			// assign to a key in the dictionary
        const QString& key,	// i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    );

    virtual int Remove(			// remove a key
        const QString& key	// i.e. del dictionary['key']
    );			// not allowed

    virtual omuPrimitive* Copy() const;

    virtual omuPrimitive* ChangeKey(
        const QString& oldKey,
        const QString& newKey);
    virtual bool HasKey(const QString& key) const;

    virtual bool ProcessDeltaQuery() const;

    virtual omuPrimitive* Summary() const;
    virtual omuPrimitive* SummaryRow(const QString& key, int&) const;

private:

};


#endif  // #ifdef bas_ModelDictIntObj_h