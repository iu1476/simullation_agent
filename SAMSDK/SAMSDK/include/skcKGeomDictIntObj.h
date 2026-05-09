/* -*- mode: c++ -*- */
#ifndef skcKGeomDictIntObj_h
#define skcKGeomDictIntObj_h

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
class skcKSketchIntObj;
class skeSketch;

//
// Class definition
//

class skcKGeomDictIntObj : public omuDictIntObjIntABC
{
public:
    // Constructors, Destructor
    skcKGeomDictIntObj(const omuShortcut& sc, const QString& modelName, uint sketchid);
    ~skcKGeomDictIntObj();

    static const char* TypeName();    // used for dynamic typing.
    omuPrimitive* FindAt(omuArguments&) const;
    //
    // Mapping (dictionary) Interface
    //
    // Get the length of the map
    int Length() const;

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

    cowListInt Keys() const;

private:
    QString   modelName;
    uint       sketchId;
};

#endif  // #ifdef skcKGeomDictIntObj_h