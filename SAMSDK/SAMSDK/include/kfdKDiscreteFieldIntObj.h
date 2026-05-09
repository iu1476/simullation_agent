/* -*- mode: c++ -*- */
#ifndef kfdKDiscreteFieldIntObj_h
#define kfdKDiscreteFieldIntObj_h

// Begin Local Includes
#include <kfdCDiscreteField.h>
#include <basShortcut.h>
#include <kfdKFieldIntObj.h>
#include <kfdKDiscreteFieldShortcut.h>

class basNewModel;

class kfdKDiscreteFieldIntObj : public kfdKFieldIntObj
{
public:
    kfdKDiscreteFieldIntObj();
    kfdKDiscreteFieldIntObj(const kfdKDiscreteFieldShortcut&);
    virtual omuPrimitive* Copy() const;
    QString Repr() const;

    // Methods
    static const char* TypeName();
    omuPrimitive* SetValues(omuArguments&);
    void ReadParameters(omuArguments& args, const basNewModelShortcut& sc,
        kfdCDiscreteField& ifb, const bool inEditMode = false);

    // Member functions
    omuPrimitive* GetLocation() const;
    omuPrimitive* GetDescription() const;
    omuPrimitive* GetDataWidth() const;
    omuPrimitive* GetDefaults() const;
    omuPrimitive* GetData() const;
    omuPrimitive* GetOrientationType() const;
    omuPrimitive* GetFieldType() const;
    omuPrimitive* GetPartLevelOrientation() const;

    // Query
    QString FullRepr() const;
    const kfdKDiscreteFieldShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;
    virtual QString CommandPath(const QString&, const QString&, omuArguments& args) const;

protected:
    // Auxiliary methods
    kfdKDiscreteFieldShortcut shortcut;

private:

};
basMEMBER_SHORTCUT_DECL(kfdCDiscreteField, kfdCDataTableList, kfdKDataTableListInDiscreteFieldShortcut)

#endif  // #ifdef kfdKDiscreteFieldIntObj_h