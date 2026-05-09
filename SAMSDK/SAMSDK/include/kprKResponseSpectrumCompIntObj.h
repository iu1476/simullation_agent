#ifndef kprKResponseSpectrumCompIntObj_h
#define kprKResponseSpectrumCompIntObj_h

// Begin local includes
#include <omuInterfaceObj.h>
#include <basShortcut.h>
#include <kprCResponseSpectrumComponent.h>

basSHORTCUT_DECL(kprCResponseSpectrumComponent, kprKResponseSpectrumComponentShortcut);
basSEQUENCE_SHORTCUT_DECL(kprCResponseSpectrumComponentList, kprCResponseSpectrumComponent, kprKResponseSpectrumComponentInResponseSpectrumComponentListShortcut);

///////////////////////////////////////////////////////////////////////////////
//
//      Definition of 'kprK_ResponseSpectrumComponentIntObj' class
//

// Class definition

class kprKResponseSpectrumComponentIntObj: public omuInterfaceObj
{
  public:
  
    kprKResponseSpectrumComponentIntObj(
	const kprKResponseSpectrumComponentShortcut&);
   ~kprKResponseSpectrumComponentIntObj();
    virtual omuPrimitive* Copy() const;

    //  Query

    omuPrimitive* GetSpectrum() const;
    omuPrimitive* GetX() const;
    omuPrimitive* GetY() const;
    omuPrimitive* GetZ() const;
    omuPrimitive* GetScale() const;
	omuPrimitive* GetTimeDuration() const;
	

    static const char* TypeName();
    
    const omuShortcut &BaseShortcut() const
        {return shortcut; }
    
  private:

    // Data members

    kprKResponseSpectrumComponentShortcut shortcut;

    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[7];
};

#endif
