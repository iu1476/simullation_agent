/* -*- mode: c++ -*- */
#ifndef odaSetIntObj_h
#define odaSetIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <omuInterfaceObj.h>
#include <odbSet.h>
#include <odaSetShortcut.h>

//
// SECTION: Forward declarations 
//


//
// SECTION: Class definition
//

class odaSetIntObj : public omuInterfaceObj
{
public:
    odaSetIntObj(const odaShortcut& sc, const odbSet&);
    odaSetIntObj(const odaSetIntObj& copy);
    ~odaSetIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Methods on object

    // Member access methods
    omuPrimitive* GetName();

    omuPrimitive* GetInstances();
    omuPrimitive* GetNodeCont();
    omuPrimitive* GetElementCont();
    omuPrimitive* GetFace();
    omuPrimitive* GetIsInternal();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    inline odbSet& set() { return _set; }

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbSet _set;
    odaShortcut shortcut; // can be odaShortcut or odaSetShortcut
    // in case of HistoryPoint.region
};

#endif  // #ifdef odaSetIntObj_h