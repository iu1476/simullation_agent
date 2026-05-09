#ifndef kamCTabular_h
#define kamCTabular_h
///////////////////////////////////////////////////////////////////////////////
// kamCTabular
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kamCAmplitude.h>
#include <clsxp2DArrayDouble.h>
#include <kamCBaselineCorrection.h>
#include <omuPrimEnum.h>
#include <clsUid.h>


class kamCTabular : public kamCAmplitude
{
public:
    kamCTabular();
    
    // Enumerations
    enum SmoothEnm 
    {
        SOLVER_DEFAULT
    };

    // Methods
    void AssertValid() const;

    // Default methods
    static inline double smoothDef();
    // command string methods
    static const char* smoothCmd();
    static const char* dataCmd();
    static const char* baselineCorrectionCmd();
    static const char* constructorCmd();

    virtual kamCAmplitude* Copy() const;


    // ODB database interface
    kamCTabular(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kamCTabular* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double smooth;
    clsxp2DArrayDouble data;
    kamCBaselineCorrectionCOW baselineCorrection;

private:
    clsUid m_ClsUid; // ODB database id

};

typedef omuPrimEnum<kamCTabular::SmoothEnm, 1> kamCTabularSmoothConst;

// Default methods implementation
inline double
kamCTabular::smoothDef()
{
    return DBL_MAX;
}

#endif // kamCTabular_h