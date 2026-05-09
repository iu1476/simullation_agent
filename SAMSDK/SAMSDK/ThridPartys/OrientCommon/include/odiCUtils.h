/* -*- mode: c++ -*- */
#ifndef odiCUtils_h
#define odiCUtils_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <QString>
#include <utfResEnum.h>

// signature string used for cyc sector part instance
#define _cyc_sector_signature_ "_sam_int_cyc_sector-"
// Check cyclic sector set name
#define HAS_CYC_STRING(sName) \
 (sName.Find(_cyc_sector_signature_) != sName.Length())

#define odiCCOMPLEXTOKEN "Complex: "

//
// SECTION: Forward declarations
//
class omiBlkBitVect;
class odiCVariableSelection;

//
// SECTION: Class definition for odiCUtils
//

class odiCUtils
{
public:

	//////////////////////
	// Basic utilities
	// TODO: These need to migrate to the infrastructure
	static QString ConvertOutputPosition(const resOutputPositionEnm outputPosition);

	static QString ConvertDataType(const resDataTypeEnm dataType);

	static QString ConvertComplexTranslatedDisplay(const resComplexDisplayEnm complexDisplay,
		float complexAngle);

	static QString ConvertComplexDisplay(const resComplexDisplayEnm complexDisplay,
		float complexAngle);

	static bool IsTensor(const resDataTypeEnm dataType);

	static bool IsSurfaceVariable(
		QString varLabel,
		resOutputPositionEnm pos
	);

	static bool IsSurfaceVariable(const odiCVariableSelection& varSel);
	static bool IsTractionVariable(QString varLabel);

	static void AssertMem(const void* ptr);
	static void Assert(int condition);

private:

	static QString ComplexAngleToString(float complexAngle);
};

#endif // #ifdef odiCUtils_h