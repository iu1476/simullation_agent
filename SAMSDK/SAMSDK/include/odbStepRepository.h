/* -*- mode: c++ -*- */
#ifndef odbStepRepository_h
#define odbStepRepository_h

// Begin local includes
#include <odbStep.h>
//TODO
#include <odbUnion.h>
#include <odbMassScaling.h>
#include <cowList.h>
#include <cowCOW.h>

// End local includes

COWLIST_DECL( odbStep, odbStepList );

// Forward declarations
class ddbDdb;
COWCOW_DECL(ddbDdb);
class odbOdb;
COWCOW_DECL(odbOdb);


class odbStepRepository 
{
    friend class odbStepRepositoryIT;
    friend class odbOdb;
public:
    int size() const;
    const odbStep& constGet(const QString& name) const;
    odbStep& get(const QString& name);
    odbStep& operator[](const QString& name);
    bool isMember(const QString& name) const;


    // Constructors

    odbStep& StaticStep(const QString& stepName, 
                         QString previousStepName="",
                         QString description="",
                         double timePeriod=1.0,
                         QString nlgeom="OFF",
                         int maxNumInc=100,
                         double initialInc=1.0,
                         double minInc=1.e-5,
                         double maxInc=1.0,
                         QString stabilizationMethod="NONE",
                         double stabilizationMagnitude=0.0002,
                         bool adiabatic=false,
                         QString timeIncrementationMethod="AUTOMATIC",
			 QString amplitude = "RAMP");
    
    odbStep& StaticLinearPerturbationStep( const QString& stepName,
                                            QString previousStepName="",
                                            QString description="",
                                            QString matrixSolver="SOLVER_DEFAULT");
    /*
    odbStep& HeatTransferStep(const QString& stepName, 
                               QString previousStepName="",
                               QString description="",
                               QString response="TRANSIENT",
                               QString amplitude="STEP",
                               QString timeIncrementationMethod="AUTOMATIC",
                               double timePeriod=1.0,
                               int maxNumInc=100,
                               double initialInc=1.0,
                               double minInc=1.e-5,
                               double maxInc=1.0,
                               double end=DBL_MAX,
                               double deltmx=0.0,
                               QString extrapolation="LINEAR",
                               QString matrixSolver="SOLVER_DEFAULT");
    
    odbStep& StaticRiksStep(const QString& stepName,
			     QString previousStepName="",
                             QString description="",
                             QString nlgeom="OFF",
                             bool adiabatic=false,
                             double maxLPF=DBL_MAX,
                             bool nodeOn=false,
                             double maximumDisplacement=0.0,
                             int monitorDof=0,
			     const odbSet& region=odbSet(),  
                             QString timeIncrementationMethod="AUTOMATIC", 
                             int maxNumInc=100,
                             double totalArcLength=1.0,
                             double initialArcInc=1.0,
                             double minArcInc=1.e-5,
                             double maxArcInc=DBL_MAX,
                             QString matrixSolver="SOLVER_DEFAULT",
                             QString extrapolation="LINEAR",
                             QString fullyPlastic="",
                             bool noStop=false,
                             bool applyContactIterations=false,
                             int contactSolutions=1,
                             int contactIterations=30,
                             bool useLongTermSolution=false); 

    odbStep& ExplicitDynamicsStep(const QString& stepName,
				   QString previousStepName="",
				   QString description="",
				   double timePeriod=1.0,
				   QString nlgeom="ON",
				   bool adiabatic=false,
				   QString timeIncrementationMethod="AUTOMATIC_GLOBAL",
				   odbUnion maxIncrement="NONE",
				   double scaleFactor=1.0,
				   double linearBulkViscosity=0.06,
				   double quadBulkViscosity=1.2,
				   odbUnion userDefinedInc="NONE",
				   odbMassScalingList msList = odbMassScalingList());
    */
  odbStep& FrequencyStep(const QString& stepName,
			  QString previousStepName="",
			  QString description="",
			  int numEigen=INT_MAX,
			  double maxEigen=DBL_MAX,
			  double shift=DBL_MAX,
  			  int vectors=0,
			  int maxIterations=30,
			  QString eigensolver="LANCZOS",
			  double minEigen=DBL_MAX,
			  int blockSize=INT_MAX,
			  int maxBlocks=INT_MAX,
			  double timePeriod=0.0,
			  QString normalization="DISPLACEMENT",
			  double propertyEvaluationFrequency=DBL_MAX,
			  QString acousticCoupling="AC_ON",
			  int numberInterval=1,
			  double intervalBias=1.0,
			  bool residualModes=false,
			  double substructureCutoffMultiplier=5.0,
			  double firstCutoffMultiplier=1.6,
			  double secondCutoffMultiplier=1.3,
			  double acousticRangeFactor=1.0);
              
  void odbStepRepository::add(const QString& stepName,
      const odbStep& step);
private:
    odbStepRepository();
    //   void setInitialStep();
    void insert(const QString& stepName,
                const odbStep& );
    void insertAfter(const QString& stepName,
                     const QString& prevStepName,
                     const odbStep& s);

    odbStepList       List;
    odbSequenceString StepNames;
    
    ddbDdbCOW m_ddb;

public: //undocumented and unsupported
    odbStepRepository(const ddbDdb& ddb);
    void setInitialStep();
    const odbStepList& stepList() const;
    const odbSequenceString& stepNames() const;

};

class odbStepRepositoryIT 
{
public:
    odbStepRepositoryIT (const odbStepRepository& );

    void first();
    void next();
    bool isDone();
    const odbStep& currentValue();
    const QString& currentKey();

private:
    odbStepRepositoryIT();
    int OffSet;
    const odbStepRepository& StepCon;
};

COWCOW_DECL(odbStepRepository);

#endif // #ifndef odbStepRepository_h

