/* -*- mode: c++ -*- */
#ifndef kloKInertiaReliefIntObj_h
#define kloKInertiaReliefIntObj_h

// Includes

// Begin Local Includes
#include <kloKLoadIntObj.h>
#include <kloCInertiaRelief.h>

// Forward declarations

// Class definition

class kloKInertiaReliefIntObj : public kloKLoadIntObj
{
public:
    kloKInertiaReliefIntObj();
    kloKInertiaReliefIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;
    virtual cowListString MemberList() const;

    //Members
    omuPrimitive* GetLocalCoordinates() const;

    //Methods
    virtual void ReadRegion(omuArguments& args,
        const QString& modelName,
        kloCLoad& load);

    virtual void ReadPropagatingParametersFromArgs(omuArguments& args,
        kloCLoad& load, kloCLoadState& state,
        bool beingCreated);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments& args,
        kloCLoad& load, kloCLoadState& state, bool beingCreated, const QString& modName);

    bool IsActiveAndUniqueInGenSteps(const kloCLoad&, QString&,
        QString&, const QString& modName);

    virtual void CheckLoad(const kloCLoad&, QString&, const QString& modName);
    void ReadDatumCsys(omuArguments&, basMdb&, const QString&,
        dtmCDatumRef&, bool beingCreated);



    static const char* TypeName(void)
    {
        return kloCInertiaRelief::constructorCmd();
    }

    int GetModelSpace();
    void SetFreeDirsForModelSpace(kloCInertiaReliefState&);
    void CheckFreeDirsInStep(const kloCInertiaRelief&,
        const kloCInertiaReliefState&);
    void CheckRefPointInStep(const kloCInertiaRelief&,
        const kloCInertiaReliefState&);

private:
    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKInertiaReliefStateIntObj : public kloKLoadStateIntObj
{
public:
    kloKInertiaReliefStateIntObj(const kloKLoadShortcut&, const QString& stepName);

    // Access Members
    omuPrimitive* GetFixed() const;
    omuPrimitive* GetFixedState() const;
    omuPrimitive* GetU1() const;
    omuPrimitive* GetU1State() const;
    omuPrimitive* GetU2() const;
    omuPrimitive* GetU2State() const;
    omuPrimitive* GetU3() const;
    omuPrimitive* GetU3State() const;
    omuPrimitive* GetUR1() const;
    omuPrimitive* GetUR1State() const;
    omuPrimitive* GetUR2() const;
    omuPrimitive* GetUR2State() const;
    omuPrimitive* GetUR3() const;
    omuPrimitive* GetUR3State() const;
    omuPrimitive* GetReferencePoint() const;
    omuPrimitive* GetReferencePointState() const;

    virtual omuPrimitive* Copy() const;
    virtual cowListString MemberList() const;

    // Members
    static const char* TypeName(void)
    {
        return kloCInertiaReliefState::pythonTypeName();
    }


private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif  // #ifdef kloKInertiaReliefIntObj_h
