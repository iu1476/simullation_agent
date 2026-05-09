/* -*- mode: c++ -*- */
#ifndef klcCLoadCase_h
#define klcCLoadCase_h

// Includes

// Begin local includes 

#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <omuPrimEnum.h>
#include <clsxpMapString2Float.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class klcCLoadCase
{
public:

    klcCLoadCase();
    ~klcCLoadCase();

    virtual klcCLoadCase* Copy() const;

    // Enum

    //  Methods  
    void Suppress();
    void Resume();

    bool IsSuppressed() const { return suppress; }

    virtual void AssertValid() const;      // Consistency checking

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag  TypeId();

    // ODB persistence
    klcCLoadCase(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

    // Data members
    clsxpMapString2Float boundaryConditions; // 8
    clsxpMapString2Float fields; // 40
    clsxpMapString2Float loads; // 72
    bool includeActiveBaseStateBC; // 104
    bool suppress; // 105

    static inline bool includeActiveBaseStateBCDef();

    // Command strings for data members

    static const char* constructorCmd(); // Name of the constructor
    static const char* setValuesCmd();
    static const char* loadCaseCmd();
    static const char* nameCmd();

    static const char* fieldsCmd();
    static const char* boundaryConditionsCmd();
    static const char* loadsCmd();
    static const char* includeActiveBaseStateBCCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

private:
    clsUid m_ClsUid;
};


COWARRAYCOW2_DECL(klcCLoadCase, cowVirtual)


inline bool klcCLoadCase::includeActiveBaseStateBCDef() {
    return true;
}

#endif // end of the definition of 'klcCLoadCase' class