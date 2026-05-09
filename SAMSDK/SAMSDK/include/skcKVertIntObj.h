/* -*- mode: c++ -*- */
#ifndef skcKVertIntObj_h
#define skcKVertIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

class skcKSketchIntObj;
class skcVertex;
class skcSketch;
//
// Class definition
//

class skcKVertIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor

    skcKVertIntObj(const QString& modelName, uint sketchid, int id);
    ~skcKVertIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Retrieve, fetch the object from its catalog
    //
    const skcVertex* Retrieve() const;
    int Id() const { return vertid; };
    const skcSketch* ParentSketch() const;

    virtual  omuPrimitive* Copy() const;
    virtual QString FullRepr() const;
    QString VertexPath() const;

    omuPrimitive* Coords() const;

protected:

private:
    QString   modelName;
    uint       sketchId;
    int        vertid;
    QString  _repr;
};

#endif  // #ifdef skcKVertIntObj_h