#ifndef kprKResponseSpectrumCompListIntObj_h
#define kprKResponseSpectrumCompListIntObj_h

// Begin local includes
#include <kprCResponseSpectrumComponent.h>
#include <basShortcut.h>
#include <omuSeqIntObj.h>

// Forward declarations
class kprCStep;

basSHORTCUT_DECL(kprCResponseSpectrumComponentList, kprKResponseSpectrumComponentListShortcut);

basMEMBER_SHORTCUT_DECL(kprCStep, kprCResponseSpectrumComponentList, kprKResponseSpectrumComponentListInResponseSpectrumStepShortcut);

// Class definition

class kprKResponseSpectrumComponentListIntObj: public omuSeqIntObj
{
  public:
  
    kprKResponseSpectrumComponentListIntObj(
	const kprKResponseSpectrumComponentListShortcut&);
   ~kprKResponseSpectrumComponentListIntObj();
    virtual omuPrimitive* Copy() const;

    //  Array functions

    virtual int Length() const;
    virtual omuPrimitive* Index(const int&) const;
    virtual omuPrimitive* Slice(const int& _lo, const int& _hi) const;
    virtual omuPrimitive* Repeat(const int& _num ) const;
    virtual omuPrimitive* Concat(omuSeqIntObj* _newSeq) const;
    virtual int Remove(const int& _index );
    virtual int RemoveSlice(const int& _lo, const int& _hi);

    //  Query

    omuPrimitive* GetResponseSpectrumComponentIntObj(int) const;

    static const char* TypeName();
    const omuShortcut &BaseShortcut() const { return shortcut; }
  private:

    // Data member

    kprKResponseSpectrumComponentListShortcut shortcut;

    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[1];
};

#endif
