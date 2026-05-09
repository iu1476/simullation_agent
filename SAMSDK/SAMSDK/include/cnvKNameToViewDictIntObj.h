/* -*- mode: c++ -*- */
#ifndef cnvKNameToViewDictIntObj_h
#define cnvKNameToViewDictIntObj_h

//
// Begin Local Includes
//

#include <omuDictIntObjInst.h>

//
// Forward Declarations
//

class omuPrimitive;
class omuPrimEnumBase;

//
// Class definition
//

class cnvKNameToViewDictIntObj : public omuDictIntObjStrABC
{
public:
    cnvKNameToViewDictIntObj(const omuShortcut&);
    ~cnvKNameToViewDictIntObj();

    virtual omuPrimitive* Copy() const;
    //  nedded to support cow_List of omu primitive cows

    static const char* TypeName();
    // used for dynamic typing.
    // Mapping (dictionary) Interface

    virtual int Length() const;
    // Get the length of the map
    virtual cowList<QString> Keys() const;
    // return a list of String keys
    omuPrimitive* Subscript(const QString& key) const;
    // retrieve a value based on the key, i.e., dictionary['key']
    int Assign(const QString&, omuPrimitive*);
    // assign to a key in the dictionary, i.e dictionary['key'] = value
    // (currently not allowed)
    int Remove(const QString&);
    // remove a key 
    // (currently not allowed)
};


#endif  // #ifdef cnvKNameToViewDictIntObj_h