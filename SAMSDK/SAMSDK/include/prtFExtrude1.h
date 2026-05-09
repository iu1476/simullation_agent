#ifndef prtFExtrude1_h
#define prtFExtrude1_h

//
// Includes
//
// Begin local includes

#include <prtFFeature.h>
#include <prtFXDirn.h>
#include <prtFXDist.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <bdoTypes.h>
#include <clsUid.h>

class ftrFeatureList;

class aioostream;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Base class definition
//

class prtFExtrude1 : public prtFFeature
{
public:
    // Constructors, Destructor
    prtFExtrude1(uint pagenum,
        bdoSpace space,
        ftrFeatureList*,
        gmlBaseSketch&,
        const gslVector&,
        const double,
        bool twist_in = false,
        double pitch_in = 0.0,
        bool draft_in = false,
        double draftAngle_in = 0.0);
    prtFExtrude1(uint pagenum,
        bdoSpace space,
        ftrFeatureList*,
        gmlBaseSketch&,
        bool,
        const gslVector&,
        const double,
        bool twist_in = false,
        double pitch_in = 0.0,
        bool draft_in = false,
        double draftAngle_in = 0.0);
    virtual ~prtFExtrude1();

    // Copy
    virtual ftrFeature* Copy() const;

    // Operators 

    bool operator==(const prtFExtrude1&) const;
    bool operator!=(const prtFExtrude1&) const;

    // Member functions

    virtual void UpdateTimeStamps();

    double GetExtrudeDistance() const;
    void SetExtrudeDistance(double);            // new extrude distance

    bool Regenerate(ftrFeatureList*);        // regenerate feature

    bool OK() const;                            // is feature sanity OK?
    void Print(aioostream&) const;                // print details

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    prtFExtrude1* DeepCopy() const
    {
        return (prtFExtrude1*)(this->ftrFeature::DeepCopy());
    }


    // Variables.  MUST be declared const since they're public


protected:

private:
    bool RegenerateExtrude();
    bool RegenerateShellExtrude();

    prtFXDirn _extrude_direction; // 600
    prtFXDist _extrude_distance; // 672

    bool _ok; // 704
    bool twist; // 705
    double pitch; // 712, 89
    bool draft; // 720
    double draftAngle; // 728, 91

public:
    // Messaging/Database interface
    prtFExtrude1(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef prtFExtrude1_h