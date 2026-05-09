#ifndef kprKDirectDampCompListIntObj_h
#define kprKDirectDampCompListIntObj_h

// Begin local includes
#include <omuSeqIntObj.h>
#include <kprKDampingShortcut.h>

class kprKDirectDampingComponentListIntObj: public omuSeqIntObj
{
public:
  
    kprKDirectDampingComponentListIntObj(
	const kprKDirectDampingComponentListShortcut&);
    virtual omuPrimitive* Copy() const;

    //  Dictionary functions

    virtual int Length() const;
    virtual omuPrimitive* Index(const int&) const;
    virtual omuPrimitive* Slice(const int& _lo, const int& _hi) const;
    virtual omuPrimitive* Repeat(const int& _num ) const;
    virtual omuPrimitive* Concat(omuSeqIntObj* _newSeq) const;
    virtual int Remove(const int& _index );
    virtual int RemoveSlice(const int& _lo, const int& _hi);

    static const char* TypeName();
    const omuShortcut &BaseShortcut() const { return shortcut; }
  private:

    // Data member

    kprKDirectDampingComponentListShortcut shortcut;

   static  omuInterfaceObj::methodTable methods[1];
   static  omuInterfaceObj::memberTable members[1];
};

#endif
