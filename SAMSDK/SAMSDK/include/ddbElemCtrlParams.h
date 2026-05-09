#ifndef ddbElemCtrlParams_h
#define ddbElemCtrlParams_h

// Begin local includes
#include <QString>
#include <cowCOW.h>
#include <odiKElemCtrlParamsShortcut.h>
#include <bmeElemCtrlParams.h>


//Forward declarations
//class omuPrimEnumBase;


class ddbElemCtrlParams  
{
public:
    ddbElemCtrlParams( const odiKElemCtrlParamsShortcut& sc );
    ddbElemCtrlParams();

    ~ddbElemCtrlParams();

    void SetElemCtrlParams(QString elemLibrary = "Standard", //Standard, Explicit
			   double hourglassStiffness = 0.0,
			   double bendingHourglass = 0.0,
			   double drillingHourglass = 0.0,
			   QString kinematicSplit = "Average strain", //Average strain, Orthogonal, Centroid
			   QString distortionControl = "Default", //Default, Yes, No
			   double lengthRatio = 0.1,
			   bool secondOrderAccuracy = false,
			   QString hourglassControl = "Enhanced", //Relax stiffness, Stiffness, Viscous, Enhanced, Combined
			   double weightFactor = 0.5,
			   double displacementHourglass = 1.0,
			   double rotationalHourglass = 1.0,
			   double outOfPlaneDisplacementHourglass = 1.0,
			   double linBlkViscosity = 1.0,
			   double quadBlkViscosity = 1.0);

    double hourglassStiffness() const;
    void setHourglassStiffness( double hs );

    double bendingHourglassStiffness() const;
    void setBendingHourglassStiffness( double bhs );

    double drillingHourglassStiffness() const;
    void setDrillingHourglassStiffness( double dhs );

    bmeKinematicSplit kinematicSplit() const;
    void setKinematicSplit( bmeKinematicSplit ks );

    bmeHourglassControl hourglassControl() const;
    void setHourglassControl( bmeHourglassControl hc );

    double weightFactor() const;
    void setWeightFactor( double wf );

    bmeStressRate stressRate() const;
    void setStressRate( bmeStressRate sr );

    bmeSoAccuracy soAccuracy() const;
    void setSoAccuracy( bmeSoAccuracy sa );

    double displacementHourglassStiffness() const;
    void setDisplacementHourglassStiffness( double dhs );

    double rotationHourglassStiffness() const;
    void setRotationHourglassStiffness( double rhs );

    double outOfPlaneHourglassStiffness() const;
    void setOutOfPlaneHourglassStiffness( double ohs );

    bmeElemLibrary elemLibrary() const;
    void setElemLibrary( bmeElemLibrary el );

    odiKElemCtrlParamsShortcut Shortcut() const { return shortcut; }

    const bmeElemCtrlParams& elemCtrlParams() const;

protected:

    const bmeElemCtrlParams& ConstGet(const ddrDdbContainer& ) const;
    bmeElemCtrlParams& Get(ddrDdbContainer& ); 
 

private:
    odiKElemCtrlParamsShortcut shortcut; // 0
    bmeElemCtrlParams m_ec; // 32

    void SetEnum(const QString& enumName,
                 omuPrimEnumBase& enm,
                 const QString& typeFound);
};

// Define class handler
COWCOW_DECL(ddbElemCtrlParams);

#endif
