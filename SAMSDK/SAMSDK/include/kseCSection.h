#ifndef kseCSection_h
#define kseCSection_h

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <cowListString.h>
#include <QString>
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kseCSection
{
public:
    kseCSection();
    // Methods
    virtual void AssertValid() const = 0;
    static const char* sectionRepositoryCmd();
    virtual QString MaterialName() const;
    virtual bool HasRebar() const;
    virtual bool UsesRebarOrientation() const;
    virtual void AddUserOrientations(cowListString&) const;
    virtual int NumTempPoints(bool thermal) const;

    // Default methods
    // command string methods
    static const char* setValuesCmd();
    static const char* constructorCmd();
    static const char* nameCmd();

    virtual kseCSection* Copy() const = 0;


    // ODB database interface
    kseCSection(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kseCSection, cowVirtual);

// Default methods implementation
#endif // kseCSection_h
