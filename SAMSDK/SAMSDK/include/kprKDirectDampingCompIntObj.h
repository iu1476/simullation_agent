#ifndef kprKirectDampingCompIntObj_h
#define kprKDirectDampingCompIntObj_h

// Begin local includes
#include <omuInterfaceObj.h>
#include <kprKDampingShortcut.h>

class kprKDirectDampingComponentIntObj: public omuInterfaceObj
{
  public:
  
    kprKDirectDampingComponentIntObj(
	const kprKDirectDampingComponentShortcut&);
   ~kprKDirectDampingComponentIntObj();  
    virtual omuPrimitive* Copy() const;

    //  Query

    omuPrimitive* GetStart() const;
    omuPrimitive* GetEnd() const;
    omuPrimitive* GetFraction() const;

    static const char* TypeName();
    
    const omuShortcut &BaseShortcut() const
        {return shortcut; }

  private:

    kprKDirectDampingComponentShortcut shortcut;

    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[4];
};

#endif
