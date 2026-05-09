/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_TextRepr.h
// 
// Description:
//    Text Representation options.   
//

#ifndef omuTextRepr_h
#define omuTextRepr_h

//
// Includes
//

//
// Begin Local Includes
//

#include <omiSingleton.h>
#include <omuInterfaceObj.h>

//
// Forward declarations 
//
class omuPrimitive;

//
// Class definition
//

class omuTextRepr : public omiSingleton<omuTextRepr>
{
    friend class omiSingleton<omuTextRepr>;

    // Constructor
    omuTextRepr();

public:
    // Destructor
    ~omuTextRepr();

    static const char* TypeName();    // used for dynamic typing.

    //////////////////////////////////////////////////////////////
    // Method functions
    omuPrimitive* SetAttributes(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Members
    int GetSimpleStyle() const;
    int GetMaxRecursion() const;
    int GetMaxElementsInSequence() const;
    int GetMaxReprStringSizeMB() const;
    double GetZeroTolerance() const;
    int GetSignificantDigits() const;
    QString GetMaxRecursionString(const omuInterfaceObj* iop = NULL) const;
    bool GetInternalMembersMethods() const
    {
        return internalMembersMethods;
    }
    bool GetSortedMembersMethods() const
    {
        return sortedMembersMethods;
    }
    bool GetTypeJournalling()
    {
        return typeJournalling;
    }
    bool GetCmdsJournalling()
    {
        return cmdsJournalling;
    }

    void SetSimpleStyle(int);
    void SetMaxRecursion(int);
    void SetMaxElementsInSequence(int);
    void SetMaxReprStringSizeMB(int);
    void SetZeroTolerance(double);
    void SetSignificantDigits(int);
    void SetMaxRecursionString(const QString&);
    void SetInternalMembersMethods(bool arg)
    {
        internalMembersMethods = arg;
    }
    void SetSortedMembersMethods(bool arg)
    {
        sortedMembersMethods = arg;
    }
    void SetTypeJournalling(bool arg)
    {
        typeJournalling = arg;
    }
    void SetCmdsJournalling(bool arg)
    {
        cmdsJournalling = arg;
    }

    bool IsSimpleStyle() const // true if sesC_TextReprEnm_Simple
    {
        return (simpleStyle == 1);
    }

private:
    // simpleStyle type should be sesC_TextReprEnm but
    // cannot be dependent on ses/com, so store as int.
    int   simpleStyle; // 0, 0
    int   maxRecursion; // 4, 1
    int   maxElementsInSequence; // 8, 2
    int   maxReprStringSizeMB; // 12, 3
    double  zeroTolerance; // 16, 2
    int   significantDigits; // 24, 3
    QString maxRecursionString; // 32, 4; 40, 5
    bool   internalMembersMethods; // 48, include internal in __methods__ list
    bool   sortedMembersMethods;   // 49, sort contents of __methods__ list
    bool   typeJournalling;        // 50, Write type info to sam.ptj
    bool   cmdsJournalling;        // 51, Write cmds info to sam.cmds

};

#endif  // #ifdef omu_TextRepr_h