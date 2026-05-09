#ifndef kamCAmplitude_h
#define kamCAmplitude_h
///////////////////////////////////////////////////////////////////////////////
// kamCAmplitude
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include

// Begin local includes
#include <omuPrimEnum.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kamCAmplitude
{
public:
    kamCAmplitude();
    // Enumerations
    enum TimeSpanEnm 
    {
        STEP,
        TOTAL
    };
    // Methods
    void AssertValid() const;

    // Default methods
    static inline TimeSpanEnm timeSpanDef();
    // command string methods
    static const char* timeSpanCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();
    static const char* amplitudeRepositoryCmd();
    static const char* nameCmd();

    virtual kamCAmplitude* Copy() const = 0;


    // ODB database interface
    kamCAmplitude(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kamCAmplitude* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    TimeSpanEnm timeSpan;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kamCAmplitude, cowVirtual);

typedef omuPrimEnum<kamCAmplitude::TimeSpanEnm, 1> kamCAmplitudeTimeSpanConst;

// Default methods implementation
inline kamCAmplitude::TimeSpanEnm kamCAmplitude::timeSpanDef()
{
    return kamCAmplitude::STEP;
}

#endif // kamCAmplitude_h
