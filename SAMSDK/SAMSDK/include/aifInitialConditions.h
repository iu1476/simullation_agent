/*   -*- mode: c++ -*-   */
#ifndef aifInitialConditions_h
#define aifInitialConditions_h

// Begin local includes
//#include <aifPredefFieldUtils.h>
#include <akwKeyword.h>
//#include <kefCXFEMCrack.h>
#include <kefCTypeTable.h>
//#include <kinCActuatorSensor.h>
//#include <kinCSurfaceToSurfaceContact.h>
#include <kinCTypeTable.h>
#include <kpfCField.h>
//#include <kpfCGeneralFieldBase.h>
//#include <kpfCHardening.h>
#include <mdlPropAttributeState.h>


// Forward declarations
class akwModelInfo;
class kpfCVelocity;
class kpfCHardening;
class kpfCMaterialAssignment;
class kpfCStressTensor;
class kpfCStress;
class kpfCTemperature;
class kpfCGeneralField;
class omuPrimTuple;


// Class definition
class aifInitialConditions: public akwKeyword
{
public:
    aifInitialConditions( const kpfCField &, const QString& initStepName,
            const QString& stepName, bool opEqualsMod,const QString& setName,
            const int maxTempSize,const int maxFieldSize, const akwModelInfo&);

    /* todo
    aifInitialConditions(const kinCActuatorSensor&,
	    const QString& theSetName, int sdvSize, const akwModelInfo&,
	    typTypeTag tag=TYP_TIX_kinCActuatorSensor);

    aifInitialConditions(const kefCXFEMCrack&, const QString &,
	    const akwModelInfo&, typTypeTag tag=TYP_TIX_kefCXFEMCrack);

    aifInitialConditions(const kinCSurfaceToSurfaceContactStd&,
	    const akwModelInfo&,
	    typTypeTag tag=TYP_TIX_kinCSurfaceToSurfaceContactStd);
    */
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    //Keyword and its options
    void WriteInitialConditionsCard(QTextStream& output) const;
    void WriteOptionsCard(QTextStream& output) const;


    //Methods for writing out the datalines
    void WriteSetMagnitudeData( QTextStream& output,
                                const double& magnitude = 0.0,
                                const bool addLineBreak = true,
                                const bool writeIfZero = true ) const;
    void WriteSetDofMagnitudeData( QTextStream& output,
                                   const QString &label,
                                   const double magnitude = 0.0,
                                   const bool addLineBreak = true,
                                   const bool writeIfZero = true ) const;
    void WriteComponentData(QTextStream& output,
                            const double& pX=0.0,
                            const double& pY=0.0,
                            const double& pZ=0.0,
                            const bool addLineBreak = true,
                            const bool writeIfZero = true ) const;
    void WriteContactData( QTextStream& output, const QString& slaveName,
                           const QString& masterName,
                           const QString& slaveNodeSet,
                           const bool addLineBreak = true,
                           const bool writeIfNull = true) const;
    void WriteStressTensorData( QTextStream& output,
                                omuPrimTuple *tensorTuple,
                                const bool addLineBreak = true,
                                const bool writeIfZero = true) const;
    void WriteRebarData( QTextStream& output, const QString& rebarName,
                         const bool addLineBreak = true,
                         const bool writeIfNull = true) const;

    void WriteFunctionData( QTextStream& output, const double& depMagnitude=0.0,
                            const double& indepMagnitude=0.0,
                            const bool addLineBreak = true,
                            const bool writeIfZero = true ) const;


    void WriteInitCondForActuatorSensor(QTextStream & output) const;
    void WriteInitCondForSurf2SurfStd(QTextStream & output) const;
    void WriteInitCondForXFEM(QTextStream & output) const;

    void WriteVelocityType( QTextStream & output) const;
    void WriteHardeningType( QTextStream & output) const;
    void WriteDistributionType( QTextStream & output) const;
    void WriteFromFileOptions( QTextStream& output ) const;
    void WriteTemperatureFromFileOptions( QTextStream& output ) const;
    void WriteVariableOption( QTextStream& output ) const;

    void WriteInitConditionsForMatAsgmt(QTextStream & output) const;
    void WriteInitConditionsForVelocity(QTextStream & output) const;
    void WriteInitConditionsForStress(QTextStream & output) const;
    void WriteInitConditionsForHardening(QTextStream & output) const;
    void WriteInitConditionsForTemperature(QTextStream & output) const;
    void WriteInitConditionsForGenField(QTextStream & output) const;

    void WriteInitialConditionsForFluidTurbulence( QTextStream &output) const;
    void WriteInitialConditionsForFluidVelocity( QTextStream &output) const;
    void WriteInitialConditionsForFluidEnergy( QTextStream &output) const;
    void WriteInitialConditionsForFluidDensity( QTextStream &output) const;

    QString QualifyMatInstName(const QString&, const QString&) const;

    const kpfCFieldCOW field;

    QString initStepName, stepName, setName, xfemName;
    bool opEqualsMod;

    //const kinCActuatorSensor actuatorSensor;
    //const kinCSurfaceToSurfaceContactStd surf2surfStd;
    //const kefCXFEMCrack xfemCrack;
    int modelSdvSize;
    int maxTempSize;
    int maxGenFieldSize;
    //aifPredefinedFieldUtils *fieldUtils;
    const akwModelInfo &modelInfo;
    typTypeTag tag;
};

#endif /* aifInitialConditions_h */
