/*   -*- mode: c++ -*-   */
#ifndef kinCMFluid_h
#define kinCMFluid_h

// Includes

// Begin local includes

#include <kinCInteraction.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <typTypeTag.h>
#include <gslDot.h>
#include <gslModelSegment.h>

// Forward declarations

class kinCMFluidState;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Class definition

class kinCMFluid: public kinCInteraction
{
public:
    kinCMFluid();
    virtual kinCInteraction *Copy() const;

    // Query

    const kinCMFluidState& ConstGetState(const QString &) const;

    // Services

    virtual kinCCategoryEnm Category() const;
    virtual void AssertValid() const;     // Consistency checking
    virtual void AssertValid(const QString& firstGeneralStep) const;
    virtual rgnCRegionList Regions(rgnCRegionType) const;

    // InteractionProperty(step) returns empty string if there is no prop
    virtual QString InteractionProperty(const QString& stepName) const;

    // Data members

    rgnCRegion		surface;
    // Static data members

    static const char* constructorCmd();
    static const char* surfaceCmd();
    static const char* interactionPropertyCmd();
    static const char* interactionPropertyStateCmd();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


    kinCMFluid *             DeepCopy() const
    { return (kinCMFluid*)(this->kinCInteraction::DeepCopy()); }

    virtual bool ValidInPerturbationStep(int procType,
                             bool canUseBaseState=true) const;

    // DDB persistence
    kinCMFluid( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};


class kinCMFluidState: public kinCInteractionState
{
public:
    kinCMFluidState();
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
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCMFluidState *             DeepCopy() const
    { return (kinCMFluidState*)(this->kinCInteractionState::DeepCopy()); }

    // DDB persistence
    kinCMFluidState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

#endif
