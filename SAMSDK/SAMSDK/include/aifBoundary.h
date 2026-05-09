/*   -*- mode: c++ -*-   */
#ifndef aifBoundary_h
#define aifBoundary_h

// Includes


// Begin local includes
#include <akwKeyword.h>
#include <kbcCBC.h>
#include <kprCTypeUtils.h>

// Forward declarations
class kbcCDisplacementBC;
class kbcCEulerianMotionBC;
class akwModelInfo;


// Class definition
class aifBoundary: public akwKeyword
{
  public:

    aifBoundary( const kbcCBC &_bc, const QString &_bcname, const QString &_stepName, /*bool _opEqualsMod,*/const QString &_regionName,bool shellToSolid,
		const akwModelInfo &mi,/*const QString& initStepName,*/const kprCEnergyEquationEnm& _energyEquation,
		const kprCTurbulenceModelEnm& _turbulenceModel,double _scaleFactor=1.);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

    bool IsBCSubmodel() const { return bcSubmodel;}
	QString BCSubmodelKwd() const { return bcSubmodelKwd;}

  private:

    void WriteBoundaryForDisplacement( QTextStream& output ) const;
    void WriteBoundaryDataForDisplacement( QTextStream& output,
                           const kbcCDisplacementBC& dispBc,
				           const bool fixed ) const;
    void WriteBoundaryDataForDisplacement( QTextStream& output,
                           const kbcCDisplacementBC& dispBc,
                           const double *magnitude, const bool fixed ) const;
    void WriteBoundaryForVelocity( QTextStream& output ) const;
    void WriteBoundaryForAcceleration( QTextStream& output ) const;
    void WriteBoundaryForType( QTextStream& output ) const;
    void WriteBoundaryForTemperature( QTextStream& output ) const;
    void WriteBoundaryForDistributedBC( QTextStream & ) const;
    void WriteBoundaryForComplexDistributedBC( QTextStream & ) const;
    void WriteBoundaryForSubmodel( QTextStream& ) const;
    void WriteBoundaryForEulerian( QTextStream& ) const;
    void WriteBoundaryForElrnMotion( QTextStream& ) const;
    void WriteBoundaryForFluidInletOutlet(QTextStream&) const;
    void WriteBoundaryForFluidWallCondition(QTextStream&) const;
    
    void WriteBoundaryCard( QTextStream& output,
        const kbcCDistribTypeConst distrib,
        const bool fixed = false,
        const int loadCaseNum = 0,
        const bool addLineBreak = true ) const;

    void WriteBoundaryCard( QTextStream& output,
        const kbcCDistribTypeConst distrib,
        const QString &doforTypeTxt,
        const bool fixed = false,
        const int loadCaseNum = 0,
        const bool addLineBreak = true ) const;

    void WriteBoundaryData( QTextStream& output,
			    const QString &dofOrTypeTxt,
			    const double magnitude = 0.0,
			    const bool fixed = false ) const;

    void WriteBoundaryTitleForTemperatureMultidof( QTextStream& output,
        const bool addLineBreak = true,
        const int loadCaseNum=0) const;

     void WriteBoundaryDataForFields(QTextStream& output,
         const QString &dofString,
         const double magnitude) const;

     void WriteBoundaryDataForDiscreteFields(QTextStream& output, const QString &dofString,
                                             const double magnitude, const int dof) const;

    void WriteFluidInletOutletCardDataline(QTextStream&, bool, const QString&,
        const QString&, const double) const;

    void CheckForSubmodelBC();
    QString GetElrnMotionSetName( const kbcCEulerianMotionBC& embc ) const;

    bool opEqualsNew;
    const kbcCBC& bc;
	const QString bcName;
    const QString stepName;
    QString regionName;
    QString amplitude;
    bool deactivate;
    bool optional;

    bool bcSubmodel;
    QString bcSubmodelKwd;
    bool shellToSolid;
    double scaleFactor;
    double submodelScale;

    QString initialStepName;
    const akwModelInfo &modelInfo;

    kprCEnergyEquationEnm energyEquation;
    kprCTurbulenceModelEnm turbulenceModel;
};

#endif
