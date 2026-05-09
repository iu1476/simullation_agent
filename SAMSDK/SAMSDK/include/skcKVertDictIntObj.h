/* -*- mode: c++ -*- */
#ifndef skcKVertDictIntObj_h
#define skcKVertDictIntObj_h

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>
#include <QString>
#include <cowListInt.h>
//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class skcSketchIntObj;
class skcSketch;

//
// Class definition
//

class skcKVertDictIntObj : public omuDictIntObjIntABC
{
public:
    // Constructors, Destructor
    skcKVertDictIntObj(const omuShortcut&, const QString& modelName, uint sketchid);
    ~skcKVertDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;		// Get the length of the map

    // get a value based on the key
    // i.e dictionary['key']
    omuPrimitive* Subscript(const int& key) const;

    // assign to a key in the dictionary
    // i.e. dictionary['key']=5
    // not allowed
    int Assign(const int& key, omuPrimitive* value);

    // remove a key
    // i.e. del dictionary['key']
    // not allowed
    int Remove(const int& key);

    virtual omuPrimitive* Copy() const;

    cowListInt  Keys() const;

    omuPrimitive* FindAt(omuArguments& args) const;

private:
    QString   modelName;
    uint       sketchId;

};

#endif  // #ifdef skcKVertDictIntObj_h