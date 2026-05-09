/* -*- mode: c++ -*- */
#ifndef odaNodeIntObj_h
#define odaNodeIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbNode.h>
#include <odaShortcut.h>

//
// SECTION: Forward declarations 
//


//
// SECTION: Class definition
//

class odaNodeIntObj : public omuInterfaceObj
{
public:
    odaNodeIntObj(const odaShortcut& sc, const odbNode&);
    odaNodeIntObj(const odaNodeIntObj& copy);
    ~odaNodeIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Methods on object

    // Member access methods
    omuPrimitive* GetLabel();
    omuPrimitive* GetInstanceName();
    omuPrimitive* GetCoord();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    inline odbNode node() const { return _node; }
    QString getPartName() const;

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbNode _node;
    odaShortcut shortcut;
};

#endif  // #ifdef odaNodeIntObj_h