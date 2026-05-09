/* -*- mode: c++ -*- */
#ifndef pyoTextReprIntObj_h
#define pyoTextReprIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <pyoSymConst.h>

//
// Forward declarations 
//
class omuPrimitive;
class omuTextRepr;

//
// Class definition
//

class pyoTextReprIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor

    pyoTextReprIntObj(const omuShortcut&);
    ~pyoTextReprIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //////////////////////////////////////////////////////////////
    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Members
    omuPrimitive* GetSimpleStyle() const;
    omuPrimitive* GetMaxRecursion() const;
    omuPrimitive* GetMaxElementsInSequence() const;
    omuPrimitive* GetMaxReprStringSizeMB() const;
    omuPrimitive* GetZeroTolerance() const;
    omuPrimitive* GetSignificantDigits() const;
    omuPrimitive* GetMaxRecursionString() const;
    omuPrimitive* GetInternalMembersMethods() const;
    omuPrimitive* GetSortedMembersMethods() const;
    omuPrimitive* GetTypeJournalling() const;
    omuPrimitive* GetCmdsJournalling() const;

    //////////////////////////////////////////////////////////////
    // Keyword names
    static const char* SimpleStyleKeyword();
    static const char* MaxRecursionKeyword();
    static const char* MaxElementsInSequenceKeyword();
    static const char* MaxReprStringSizeMBKeyword();
    static const char* ZeroToleranceKeyword();
    static const char* SignificantDigitsKeyword();
    static const char* MaxRecursionStringKeyword();
    static const char* InternalMembersMethodsKeyword();
    static const char* SortedMembersMethodsKeyword();
    static const char* TypeJournallingKeyword();
    static const char* CmdsJournallingKeyword();

    //  virtual copy
    virtual omuPrimitive* Copy() const;

private:
    omuTextRepr& textRepr;

};

#endif  // #ifdef pyoTextReprIntObj_h