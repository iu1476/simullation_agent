/*   -*- mode: c++ -*-   */
#ifndef aifCLoad_h
#define aifCLoad_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifCLoad.h
//
// Description:  Converter for *CLoad
//

// Includes
// Begin local includes
#include <akwKeyword.h>
#include <kloCLoad.h>
#include <cowMapInt2ListInt.h>
#include <mdlPropAttributeState.h>
#include <mdlPropagationStatus.h>
#include <omuTablePtr.h>

// Forward declarations
class akwModelInfo;
class dtmCDatumRef;
class kloCLoad;
class kfdCExpressionField;
// Class definition

class aifCLoad : public akwKeyword
{
public:
	aifCLoad(const kloCLoad& cload, const QString& stepName, bool opEqualsNew, const akwModelInfo& modelInfo,
		const QString& opti, const bool _bCyclicMode, const int _nCyclicMode, double _scaleFactor = 1);

	virtual void Write(QTextStream&) const;
	virtual akwKeyword* Copy() const;

private:

	// Print functions
	void WriteCloadForConcForce(QTextStream&) const;
	void WriteCloadForMoment(QTextStream&) const;
	/*todo
	void WriteCloadForBoltLoad(QTextStream &) const;
	void WriteCloadForPegLoad(QTextStream &) const;
	void WriteCloadForConcPoreFluid(QTextStream &) const;
	void WriteCloadForInwardVolAccel(QTextStream &) const;
	void WriteCloadForRefPressure(QTextStream &) const;
	*/
	void WriteCloadCard(QTextStream&, const int loadCase, const bool useFollower = false) const;
	/*todo
	void WriteBaseData(QTextStream &, const double magnitude, const QString &label,
		const bool addLineBreak = true, const bool writeIfZero = true) const;
	void WriteBaseData(QTextStream &, const QString &nodeLabel, const double magnitude,
		const QString &label, const bool addLineBreak = true,
		const bool writeIfZero = true) const;
	
	void WriteExpressionFieldData(QTextStream &out, const omuTablePtr *pointMap,
		const cowMapInt2ListInt &nodeMap, const kfdCExpressionField &field,
		const double &magnitude, const QString &label) const;
	*/

	// Data members
	const kloCLoad& load; // 8, 1
	QString stepName, amplitude, setName; // 16, 2; 24, 3; 32, 4; 40, 5; 48, 6; 56, 7; 
	const akwModelInfo& modelInfo; //64, 8
	double scaleFactor; // 72, 9
	bool opEqualsNew, deactivate, optional, m_bCyclicMode; // 80, 81, 82, 83
	int m_nCyclicMode; // 84, 21
};

#endif /* aifCLoad_h */