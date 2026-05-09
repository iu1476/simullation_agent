/* -*- mode: c++ -*- */
#ifndef mesElementIntObj_h
#define mesElementIntObj_h

class bmeElementClass;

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

class mesElementIntObj : public omuInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    mesElementIntObj(const ftrPrimaryObjShortcut& po,
        const bmgHitRecord& rec);

    ~mesElementIntObj();

    mesElementIntObj(const mesElementIntObj&);

    // Equality operator
    mesElementIntObj& operator=(const mesElementIntObj&);

    static const char* TypeName();    // used for dynamic typing.

    ///////////////////////////////////////////////////////////////
    // Query
    const bmgHitRecord& Record() const { return record; }

    omuPrimitive* GetConnectivity(void);
    omuPrimitive* GetLabel(void);
    omuPrimitive* GetType(void);
    omuPrimitive* GetInstanceName(void);

    omuPrimitive* GetCentroid(void);

    omuPrimitive* GetFaces();
    omuPrimitive* GetEdges();
    omuPrimitive* GetNodes();
    omuPrimitive* GetAdjacentElements();

    omuPrimitive* SetValues(omuArguments& args);

    omuPrimitive* GetHostGeometry();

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

    const bmeElementClass* GetElementClass(uint& classElemIndex) const;
    bmgHitRecord record; // 584
    ftrPrimaryObjShortcut owner; // owner part or assembly object
    int timeStamp;  // to determine if this object has become invalid 
};


#endif  // #ifdef mesElementIntObj_h