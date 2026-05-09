#ifndef odbElemCtrlParams_h
#define odbElemCtrlParams_h

// Begin local includes
#include <cowCOW.h>
#include <cowArrayCOW.h>
#include <QString>
#include <ddbElemCtrlParams.h>

// Forward declarations
class ddbElemCtrlParams;
COWCOW_DECL(ddbElemCtrlParams);

class odbElemCtrlParams
{
public:    // undocumented and unsupported
	odbElemCtrlParams();
	odbElemCtrlParams(QString elemLibrary, //Standard, Explicit
		double hourglassStiffness = 0.0,
		double bendingHourglass = 0.0,
		double drillingHourglass = 0.0,
		QString kinematicSplit = "Average strain", //Average strain, Orthogonal, Centroid
		QString distortionControl = "Default Distortion Control", //Distortion Control ON 
		//Distortion Control OFF 
		//Default Distortion Control
		double lengthRatio = 0.1,
		bool secondOrderAccuracy = false,
		QString hourglassControl = "Enhanced", //Default Hourglass Control, Relax stiffness, Stiffness, Viscous, Enhanced, Combined
		double weightFactor = 0.5,
		double displacementHourglass = 1.0,
		double rotationalHourglass = 1.0,
		double outOfPlaneDisplacementHourglass = 1.0,
		double linBlkViscosity = 1.0,
		double quadBlkViscosity = 1.0);


private:
	ddbElemCtrlParamsCOW m_ElemCtrlParams;

private:
	bool m_hasValue; // 16

public:
	bool HasValue() const;
	const ddbElemCtrlParams& ElemCtrlParams() const;

};

#endif //odbElemCtrlParams_h