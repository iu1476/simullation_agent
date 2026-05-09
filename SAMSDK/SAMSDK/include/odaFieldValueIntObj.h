/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaFieldValueIntObj.h
// 
// Description:
//

#ifndef odaFieldValueIntObj_h
#define odaFieldValueIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <odbFieldValue.h>
#include <odbEnum.h>
#include <odaShortcut.h>
#include <omuInterfaceObj.h>

//
// SECTION: Forward declarations 
//


//
// SECTION: Class definition
//

class odaFieldValueIntObj : public omuInterfaceObj
{
public:
	odaFieldValueIntObj(const odaShortcut& sc, const odbFieldValue& val);
	odaFieldValueIntObj(const odaFieldValueIntObj& copy);
	~odaFieldValueIntObj();

	// used for dynamic typing.
	static const char* TypeName();

	// Methods on object

	// Member access methods
	omuPrimitive* GetInstance();
	omuPrimitive* GetElementLabel();
	omuPrimitive* GetNodeLabel();
	omuPrimitive* GetPosition();
	omuPrimitive* GetPrecision();
	omuPrimitive* GetSectionPoint();
	omuPrimitive* GetLocalCoordSystem();
	omuPrimitive* GetLocalCoordSystemDouble();
	omuPrimitive* GetIntegrationPoint();
	omuPrimitive* GetType();
	omuPrimitive* GetBaseElementType();
	omuPrimitive* GetFace();

	// Data Member access methods
	omuPrimitive* GetDataInNodes();
	omuPrimitive* GetData();
	omuPrimitive* GetConjugateData();
	omuPrimitive* GetDataDouble();
	omuPrimitive* GetConjugateDataDouble();
	omuPrimitive* GetMagnitude();
	omuPrimitive* GetMises();
	omuPrimitive* GetTresca();
	omuPrimitive* GetPress();
	omuPrimitive* GetInv3();
	omuPrimitive* GetMaxPrinc();
	omuPrimitive* GetMidPrinc();
	omuPrimitive* GetMinPrinc();
	omuPrimitive* GetMinInPlanePrinc();
	omuPrimitive* GetMaxInPlanePrinc();
	omuPrimitive* GetOutoffPlanePrinc();

	// numeric/superposition
	virtual omuInterfaceObj* Coerce(omuArguments&) const;

	omuPrimitive* AddOperation(omuInterfaceObj*) const;
	omuPrimitive* SubOperation(omuInterfaceObj*) const;
	omuPrimitive* MulOperation(omuInterfaceObj*) const;
	omuPrimitive* DivOperation(omuInterfaceObj*) const;

	omuPrimitive* UnaryNegative() const;
	omuPrimitive* Absolute() const;

	static omuPrimitive* Asin(omuArguments& args);
	static omuPrimitive* Acos(omuArguments& args);
	static omuPrimitive* Atan(omuArguments& args);
	static omuPrimitive* Cos(omuArguments& args);
	static omuPrimitive* DegreeToRadian(omuArguments& args);
	static omuPrimitive* Exp(omuArguments& args);
	static omuPrimitive* Exp10(omuArguments& args);
	static omuPrimitive* Log(omuArguments& args);
	static omuPrimitive* Log10(omuArguments& args);
	static omuPrimitive* Power(omuArguments& args);
	static omuPrimitive* RadianToDegree(omuArguments& args);
	static omuPrimitive* Sin(omuArguments& args);
	static omuPrimitive* Sqrt(omuArguments& args);
	static omuPrimitive* Tan(omuArguments& args);

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	//
	inline odbFieldValue& theObject() { return FieldValue; }
	inline const odbFieldValue& constObject() const { return FieldValue; }

	const omuShortcut& BaseShortcut() const { return shortcut; }

private:
	odbFieldValue FieldValue; // 584

	static omuPrimitive* UnaryFuncHandler(
		omuArguments& args,
		odbEnum::odbMathOperationEnum op
	);

	omuPrimitive* BasicMathHandler(
		omuInterfaceObj*,
		odbEnum::odbMathOperationEnum op
	) const;

	odaShortcut shortcut;
};

#endif // #ifdef odaFieldValueIntObj_h