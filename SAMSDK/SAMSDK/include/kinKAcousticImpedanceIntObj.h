/* -*- mode: c++ -*- */
#ifndef kinKAcousticImpedanceIntObj_h
#define kinKAcousticImpedanceIntObj_h

// Includes

// Begin Local Includes
#include <kinKInteractionIntObj.h>

// Forward declarations

class kinKAcousticImpedanceIntObj: public kinKInteractionIntObj
{
public:
    kinKAcousticImpedanceIntObj();
    kinKAcousticImpedanceIntObj(const kinKInteractionShortcut&);
    static const char *TypeName();
    virtual omuPrimitive* Copy() const;

    // Methods
    virtual omuPrimitive* SetParameters(omuArguments&);
    virtual omuPrimitive* ModifyParameters(omuArguments&);

    // Hook Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kinCInteraction &interaction, kinCInteractionState &state, bool beingCreated);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kinCInteraction &interaction,kinCInteractionState &state,bool beingCreated);
    virtual void ReadRegion(omuArguments& args, const QString& modelName,
                            kinCInteraction& interaction);

    // Non-propagating members
    omuPrimitive* GetSurface() const;
    omuPrimitive* GetDefinition() const;
    omuPrimitive* GetNonreflectingType() const;
    omuPrimitive* GetRadius() const;
    omuPrimitive* GetSemimajorAxis() const;
    omuPrimitive* GetEccentricity() const;
    omuPrimitive* GetCenterCoordinates() const;
    omuPrimitive* GetDirectionCosine() const;

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kinKAcousticImpedanceStateIntObj: public kinKInteractionStateIntObj
{
public:
    kinKAcousticImpedanceStateIntObj(const kinKInteractionShortcut&,
                             const QString&);
    static const char *TypeName();
    virtual omuPrimitive* Copy() const;

    // No Methods

    // Propagating Members
    omuPrimitive* GetInteractionProperty() const;
    omuPrimitive* GetInteractionPropertyState() const;

private:
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif
