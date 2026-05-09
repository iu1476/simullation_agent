/* -*- mode: c++ -*- */
#ifndef mesNodeIntObj_h
#define mesNodeIntObj_h


//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <bmgHitRecord.h>
#include <ftrPrimaryObjShortcut.h>

// End local includes

class basMdb;

//
// Class definition
//

class mesNodeIntObj : public omuInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    mesNodeIntObj(const ftrPrimaryObjShortcut& po, const bmgHitRecord& rec);

    ~mesNodeIntObj();

    mesNodeIntObj(const mesNodeIntObj&);

    // Equality operator
    mesNodeIntObj& operator=(const mesNodeIntObj&);

    static const char* TypeName();    // used for dynamic typing.

    ///////////////////////////////////////////////////////////////
    // Query
    const bmgHitRecord& Record() const { return record; }

    // dassy.parti['part1'].node[i].nodalcoordinates

    omuPrimitive* GetNodalCoordinates(void);
    omuPrimitive* GetLabel(void);
    omuPrimitive* GetInstanceName(void);

    omuPrimitive* GetEdges();
    omuPrimitive* GetElements();
    omuPrimitive* GetFaces();
    omuPrimitive* GetHostGeometry(omuArguments&) const;

    omuPrimitive* SetValues(omuArguments& args);

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual QString FullRepr() const;
    virtual QString MyRepr() const;
    virtual QString MyFullRepr() const;
    const ftrPrimaryObjShortcut& Owner() const { return owner; }

    virtual QString CommandPath(const QString&, const QString&,
        omuArguments&) const;

protected:
    QString ParentPath() const;

    bool EditLabel(basMdb& mdb, int oldLabel, int newLabel);

private:

    bmgHitRecord record;
    ftrPrimaryObjShortcut owner; // owner part or assembly object
    int timeStamp;  // to determine if this object has become invalid
};

#endif  // #ifdef mesNodeIntObj_h