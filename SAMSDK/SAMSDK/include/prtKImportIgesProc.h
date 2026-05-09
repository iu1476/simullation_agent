/* -*- mode: c++ -*- */
#ifndef prtKImportIgesProc_h
#define prtKImportIgesProc_h

//
// Begin Local Includes
//
#include <cowListInt.h>
#include <cowListString.h>
#include <prtKImportGeometryProc.h>
#include <ptoKPartRepository.h>

//
// Forward Declarations
//
class modCDialogStep;
class modCFloatStep;
class modCWarningStep;
class modCScaleStep;

//
// Class definition
//

class prtKImportIgesProc : public prtKImportGeometryProc
{
public:
	// Constructors, Destructor

	prtKImportIgesProc(bool sketch = false);
	~prtKImportIgesProc();

protected:
	void StepTerminatedHook(const modCStep&);

	QString Format()const;
	QString CADName()const;
	omuArguments GetOpenFileArguments()const;
	void SetData(int partNum, int seqNum);
	void GetUserOptionData(omuPrimTuple& values);
	void SetOptionData(omuPrimTuple& optionData);
	int GetDefaultTopology();

private:
	void scanEntities();
	void scanHeader();
	void scanLevels();

private:
	bool allLayers; // 2024
	bool msboOption; // 2025
	int trimCurvePreference; // 2028, 507

	cowListInt scanLayerIds; // 2032, 508
	cowListInt scanEntityIds; // 2064, 516
	cowListString scanEntityNames; // 2096
	cowListInt scanQuantities; // 2128
	cowListString scanSupported; // 2160
	cowListString scanHeaderLines; // 2192

	cowListInt includedLayerIds; // 2224
	cowListInt supportedIds; // 2256
	cowListInt surfaceIds; // 2288
};

#endif // #ifdef prtKImportIgesProc_h