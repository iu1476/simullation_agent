/*   -*- mode: c++ -*-   */
#ifndef kinCAcousticImpedance_h
#define kinCAcousticImpedance_h

// Includes

// Begin local includes

#include <kinCInteraction.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <typTypeTag.h>
#include <gslDot.h>
#include <gslModelSegment.h>

// Forward declarations

class kinCAcousticImpedanceState;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Class definition

class kinCAcousticImpedance : public kinCInteraction
{
public:
    kinCAcousticImpedance();
    virtual kinCInteraction* Copy() const;

    // Query

    const kinCAcousticImpedanceState& ConstGetState(const QString&) const;

    // Services

    virtual kinCCategoryEnm Category() const;
    virtual void AssertValid() const;     // Consistency checking
    virtual void AssertValid(const QString& firstGeneralStep) const;
    virtual rgnCRegionList Regions(rgnCRegionType) const;

    // InteractionProperty(step) returns empty string if there is no prop
    virtual QString InteractionProperty(const QString& stepName) const;

    // Data members

    rgnCRegion		surface;
    kinCAcousticDefEnm definition;
    kinCNonreflTypeEnm nonreflectingType;
    double		radius;
    double		semimajorAxis;
    double		eccentricity;
    gslDot		centerCoordinates;
    gslModelSegment	directionCosine;

    // Static data members

    static inline kinCAcousticDefEnm	definitionDef();
    static inline kinCNonreflTypeEnm	nonreflectingTypeDef();
    static inline double		radiusDef();
    static inline double		semimajorAxisDef();
    static inline double		eccentricityDef();
    static inline gslModelSegment	directionCosineDef();

    static const char* constructorCmd();
    static const char* surfaceCmd();
    static const char* definitionCmd();
    static const char* nonreflectingTypeCmd();
    static const char* radiusCmd();
    static const char* semimajorAxisCmd();
    static const char* eccentricityCmd();
    static const char* centerCoordinatesCmd();
    static const char* directionCosineCmd();
    static const char* interactionPropertyCmd();
    static const char* interactionPropertyStateCmd();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


    kinCAcousticImpedance* DeepCopy() const
    {
        return (kinCAcousticImpedance*)(this->kinCInteraction::DeepCopy());
    }

    virtual bool ValidInPerturbationStep(int procType,
        bool canUseBaseState = true) const;

    // DDB persistence
    kinCAcousticImpedance(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};


class kinCAcousticImpedanceState : public kinCInteractionState
{
public:
    kinCAcousticImpedanceState();
    virtual kinCInteractionState* Copy() const;

    // Services

    virtual void AssertValid() const;
    virtual void Modify(const kinCInteractionState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;

    // Data members

    mdlPropString interactionProperty;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    kinCAcousticImpedanceState* DeepCopy() const
    {
        return (kinCAcousticImpedanceState*)(kinCInteractionState::DeepCopy());
    }

    // DDB persistence
    kinCAcousticImpedanceState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};


inline kinCAcousticDefEnm kinCAcousticImpedance::definitionDef()
{
    return kinC_TABULAR;
}

inline kinCNonreflTypeEnm kinCAcousticImpedance::nonreflectingTypeDef()
{
    return kinC_PLANAR;
}

inline double kinCAcousticImpedance::radiusDef()
{
    return 1.0;
}

inline double kinCAcousticImpedance::semimajorAxisDef()
{
    return 1.0;
}

inline double kinCAcousticImpedance::eccentricityDef()
{
    return 0.0;
}

inline gslModelSegment kinCAcousticImpedance::directionCosineDef()
{
    return gslModelSegment(gslDot(), gslDot(0.0, 0.0, 1.0));
}

#endif