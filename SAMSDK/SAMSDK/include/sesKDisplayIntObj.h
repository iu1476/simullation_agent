/* -*- mode: c++ -*- */
#ifndef sesKDisplayIntObj_h
#define sesKDisplayIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// Forward Declarations
//
class smgScene;

//
// Class definition
//

class sesKDisplayIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor
    sesKDisplayIntObj(const omuShortcut&, smgScene*);
    sesKDisplayIntObj(const sesKDisplayIntObj& copy);
    ~sesKDisplayIntObj();

    static const char* TypeName() { return "DisplayObject"; }

    //
    // Overridden virtual copy constructor
    //
    virtual omuPrimitive* Copy() const = 0;

    const smgScene* ConstGetScene() const { return scene; }
    smgScene* GetScene() { return scene; }

private:
    smgScene* scene;
};

#endif  // #ifdef sesKDisplayIntObj_h