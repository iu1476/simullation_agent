/* -*- mode: c++ -*- */
#ifndef oslKSelectionOptionsIntObj_h
#define oslKSelectionOptionsIntObj_h


// Begin Local Includes

#include <omuInterfaceObj.h>


// Forward declarations

class omuPrimitive;
class sesCPickGC;


// Class definition

class oslKSelectionOptionsIntObj : public omuInterfaceObj
{
public:

    // Constructor.
    oslKSelectionOptionsIntObj();

    // Destructor.
    ~oslKSelectionOptionsIntObj();

    //
    omuPrimitive* Copy() const;

    //
    static const char* TypeName();

    // Methods
    omuPrimitive* SetValues(omuArguments&);

    // Members
    omuPrimitive* GetSelectClosest();
    omuPrimitive* GetSelectThrough();
    omuPrimitive* GetSelectionApertureShape();
    omuPrimitive* GetSelectionCriteria();
    omuPrimitive* GetUsePreselection();
    omuPrimitive* GetDrawIsoLines();

private:

    const sesCPickGC& GetSelectionOptions() const;
};


#endif  // #ifdef oslKSelectionOptionsIntObj_h