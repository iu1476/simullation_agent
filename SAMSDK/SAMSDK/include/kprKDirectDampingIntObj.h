#ifndef kprKDirectDampingIntObj_h
#define kprKDirectDampingIntObj_h

// Begin local includes
#include <omuInterfaceObj.h>
#include <kprKDampingShortcut.h>

// Forward declarations

class kprKDirectDampingIntObj: public omuInterfaceObj
{
  public:
  
    kprKDirectDampingIntObj(const kprKDirectDampingShortcut&);
   ~kprKDirectDampingIntObj();  
    virtual omuPrimitive* Copy() const;

    //  Query

    omuPrimitive* GetComponentsIntObj() const;

    static const char *TypeName();

    const omuShortcut &BaseShortcut() const
        {return shortcut; }

  protected:

    // Data member

    kprKDirectDampingShortcut shortcut;
	   
    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[2];
};

#endif
