#ifndef kseCTransverseShearBeam_h
#define kseCTransverseShearBeam_h

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

#include <float.h>

// Begin local includes
#include <omuPrimEnum.h>
//#include <memAllocationOperators.h>
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

//class kseCTransverseShearBeam : public mem_AllocationOperators
class kseCTransverseShearBeam 
{
public:
    kseCTransverseShearBeam();
    // Enumerations
    enum SlendernessCompensationEnm { COMPUTED, VALUE, ANALYSIS_DEFAULT};
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline double k23Def();
    static inline double k13Def();
    static inline double slendernessCompensationDef();
    // command string methods
    static const char* k23Cmd();
    static const char* k13Cmd();
    static const char* slendernessCompensationCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();
    static const char* scfDefinitionCmd();

    virtual kseCTransverseShearBeam* Copy() const;

    // ODB database interface
    kseCTransverseShearBeam(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double k23;
    double k13;
    double slendernessCompensation;
    SlendernessCompensationEnm scfDefinition;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kseCTransverseShearBeam, cowVirtual);

typedef omuPrimEnum<kseCTransverseShearBeam::SlendernessCompensationEnm,1> kseCTransverseShearBeamSlendernessCompensationConst;

// Default methods implementation
inline double kseCTransverseShearBeam::k23Def()
{
    return DBL_MAX;
}

inline double kseCTransverseShearBeam::k13Def()
{
    return DBL_MAX;
}

inline double kseCTransverseShearBeam::slendernessCompensationDef()
{
    return 0.25;
}

#endif // kseCTransverseShearBeam_h
