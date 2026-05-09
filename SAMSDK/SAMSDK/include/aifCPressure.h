/*   -*- mode: c++ -*-   */
#ifndef aifCPressure_h
#define aifCPressure_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifCPressure.h
//
// Description:  Converter for *CPressure
//

// Includes
// Begin local includes
#include <akwKeyword.h>
#include <kloCPressure.h>
#include <cowMapInt2ListInt.h>
#include <mdlPropAttributeState.h>
#include <mdlPropagationStatus.h>
#include <omuTablePtr.h>

// Forward declarations
class akwModelInfo;
class dtmCDatumRef;
class kloCLoad;
class kloCPressure;
class kfdCExpressionField;
// Class definition

class aifCPressure : public akwKeyword
{
  public:
	  aifCPressure(const kloCLoad &cload, const QString &_loadName, const QString &step, const akwModelInfo &model, const QString &set, double _scaleFactor = 1);

	  virtual void Write(QTextStream&) const;
	  virtual akwKeyword* Copy() const;

  private:

    // Print functions
	  //todo
	  /*void WriteCloadForConcForce(QTextStream &) const;
	  void WriteCloadForMoment(QTextStream &) const;
	  void WriteCloadForBoltLoad(QTextStream &) const;
	  void WriteCloadForPegLoad(QTextStream &) const;
	  void WriteCloadForConcPoreFluid(QTextStream &) const;
	  void WriteCloadForInwardVolAccel(QTextStream &) const;
	  void WriteCloadForRefPressure(QTextStream &) const;

	  void WriteCloadCard(QTextStream &, const int loadCase,
		  const bool useFollower = false) const;
	  void WriteBaseData(QTextStream &, const double magnitude, const QString &label,
		  const bool addLineBreak = true, const bool writeIfZero = true) const;
	  void WriteBaseData(QTextStream &, const QString &nodeLabel, const double magnitude,
		  const QString &label, const bool addLineBreak = true,
		  const bool writeIfZero = true) const;
	  void WriteExpressionFieldData(QTextStream &out, const omuTablePtr *pointMap,
		  const cowMapInt2ListInt &nodeMap, const kfdCExpressionField &field,
		  const double &magnitude, const QString &label) const;*/

	  // Data members
	  const kloCLoad &load;
	  QString loadName;
	  QString stepName, amplitude, setName;
	  const akwModelInfo &modelInfo;
	  double scaleFactor;
	  bool opEqualsNew, deactivate, optional, m_bCyclicMode;
	  int m_nCyclicMode;
};

#endif /* aifCPressure_h */
