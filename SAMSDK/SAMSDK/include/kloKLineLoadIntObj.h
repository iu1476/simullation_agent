/* -*- mode: c++ -*- */
#ifndef kloKLineLoadIntObj_h
#define kloKLineLoadIntObj_h

// Begin Local Includes
#include <kloKVectorIntObj.h>
#include <kloCLineLoad.h>

class kloKLineLoadIntObj: public kloKVectorIntObj
{
public:
    kloKLineLoadIntObj();
    kloKLineLoadIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;

    // Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load,kloCLoadState & state, bool beingCreated);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load,kloCLoadState & state,bool beingCreated,
                    const QString& modName);

    omuPrimitive* GetDistribution() const;
    omuPrimitive* GetSystemType() const;
    static const char *TypeName(void) { return kloCLineLoad::constructorCmd(); }

private:
    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKLineLoadStateIntObj: public kloKVectorStateIntObj
{
public:
    kloKLineLoadStateIntObj(const kloKLoadShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    static const char *TypeName(void)
        { return kloCLineLoadState::pythonTypeName(); }
};
#endif  // #ifdef kloKLineLoadIntObj_h
