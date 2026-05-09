/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaFieldOutputIntObj.h
// 
// Description:
//

#ifndef odaFieldOutputIntObj_h
#define odaFieldOutputIntObj_h

//
// Begin Local Includes
//
#include <odbFieldOutput.h>
#include <odbSequenceFieldOutput.h>
#include <odaShortcut.h>

#include <omuInterfaceObj.h>



//
// SECTION: Class definition
//

class odaFieldOutputIntObj : public omuInterfaceObj
{
public:
    odaFieldOutputIntObj( const odaShortcut &sc, const odbFieldOutput  &o );
    odaFieldOutputIntObj( const odaFieldOutputIntObj  &o );
    ~odaFieldOutputIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    // Methoda on object
    omuPrimitive*  AddData(omuArguments& args);
    omuPrimitive*  DeleteData(omuArguments& args);
    omuPrimitive*  GetSubset(omuArguments& args);
    omuPrimitive*  GetScalar(omuArguments& args);
    omuPrimitive*  GetTransformed(omuArguments& args);
    omuPrimitive* GetNodeSValues(omuArguments& args);

    // Member access methoda
    omuPrimitive*  GetName();
    omuPrimitive*  GetDescription();
    omuPrimitive*  GetType();
    omuPrimitive*  GetIsComplex();
    omuPrimitive*  GetValidInvar();
    omuPrimitive*  GetComponentLabels();
    omuPrimitive*  GetPosition();
    // FieldValue/Location access 
    omuPrimitive*  GetFieldValues();
    omuPrimitive*  GetFieldLocation();
    omuPrimitive*  GetBaseElementTypes();

    // numeric/superposition
    virtual omuInterfaceObj *Coerce(omuArguments &) const;

    omuPrimitive *AddOperation(omuInterfaceObj *) const;
    omuPrimitive *SubOperation(omuInterfaceObj *) const;
    omuPrimitive *MulOperation(omuInterfaceObj *) const;
    omuPrimitive *DivOperation(omuInterfaceObj *) const;

    omuPrimitive *UnaryNegative() const;
    omuPrimitive *Absolute() const;

    static omuPrimitive *Asin( omuArguments &args ) ;
    static omuPrimitive *Acos( omuArguments &args ) ;
    static omuPrimitive *Atan( omuArguments &args ) ;
    static omuPrimitive *Cos( omuArguments &args ) ;
    static omuPrimitive *DegreeToRadian( omuArguments &args ) ;
    static omuPrimitive *Exp( omuArguments &args ) ;
    static omuPrimitive *Exp10( omuArguments &args ) ;
    static omuPrimitive *Log( omuArguments &args ) ;
    static omuPrimitive *Log10( omuArguments &args ) ;
    static omuPrimitive *Power( omuArguments &args ) ;
    static omuPrimitive *RadianToDegree( omuArguments &args ) ;
    static omuPrimitive *Sin( omuArguments &args ) ;
    static omuPrimitive *Sqrt( omuArguments &args ) ;
    static omuPrimitive *Tan( omuArguments &args ) ;
    static omuPrimitive *Amplitude( omuArguments &args );
    static omuPrimitive *Phase( omuArguments &args );
    static omuPrimitive *Re( omuArguments &args );
    static omuPrimitive *Im( omuArguments &args );
    static omuPrimitive *MaxEnvelope( omuArguments &args );
    static omuPrimitive *MinEnvelope( omuArguments &args );

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive  *Copy () const;

    virtual odbFieldOutput& theObject();
    virtual const odbFieldOutput& constObject() const;

    virtual QString fieldName() const { return FieldOutputObj.name(); }

    virtual QString FullRepr() const;

    const omuShortcut &BaseShortcut() const { return shortcut;}
    void SetRepr(const QString &val);

private:
    odbFieldOutput FieldOutputObj;

    static omuPrimitive *UnaryFuncHandler(omuArguments &args,
                                           odbEnum::odbMathOperationEnum op);
    omuPrimitive *BasicMathHandler(omuInterfaceObj *,
                                    odbEnum::odbMathOperationEnum op) const;
    static omuPrimitive *EnvelopeHandler( omuArguments &args, bool max);

    odaShortcut shortcut;
    QString m_repr;
};

#endif  // #ifdef odaFieldOutputIntObj_h
