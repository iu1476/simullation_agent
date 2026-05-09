#ifndef MAPMODELC_h
#define MAPMODELC_h

// Begin local includes
//#include <mem_AllocationOperators.h>
/* TODO 
#include <Element.h>
#include <mapConst.h>
#include <mapPartInstance.h>
*/
#include <QString>
// End local includes
class ElementDb;
class bcu_HshLstInt;
class mapElementClass;


typedef double** Coordinates;

typedef enum
{
  CURRENT_MODEL = 1,
  PRIOR_MODEL
}
ModelVersion;

typedef enum
{
  SOLVER_STANDARD = 1,
  SOLVER_EXPLICIT
}
Solver;

typedef enum
{
  MAPDEBUG_openGeneral,
  MAPDEBUG_priorConstruction,
  MAPDEBUG_currentConstruction,
  MAPDEBUG_priorFields,
  MAPDEBUG_currentFields
}
mapModelDebug;

//class mapModel  
//{
//public:
//  /* Current Model Constructor */
//  mapModel(const int adbId, 
//	    const unsigned int* commonBlockVariables);
//  /* Prior Model Constructor */
//  mapModel(const char* priorModelName,
//	    const mapMethod remapMethod,
//	    const int step,
//	    const int increment, 
//	    const double* transform);
//  void TransferStateFrom(mapModel& prior_Model, 
//                         const char* mirrorAxes, 
//                         const double* origin,
//                         const double guessScale);
//  void TransferTemperatureFrom(mapModel& prior_Model,
//                               const mapMethod& remapMethod,			  
//                               const double* transform,
//                               const double classificationTolerance);
//  void TransferEnergyTo(double* wholeModelEnergyArray);
//  Solver SolverUsed() {return solver;}
//
//  ~mapModel();
//
//private:
//  /* Attributes */
//  ModelVersion   modelVersion;
//  Solver         solver;
//  int            numDim;
//  int            numNodes;
//  const QString modelName;
//  char*          extrapolatedName;
//  char*          modelDate;
//  int            totalWarnings;
//  int            totalNodeWarnings;
//  int            step;
//  int            increment;
//  int            odbFrameNumber;
//  int            totalElementClasses;
//  int            totalElementClassesWithState;
//  int            totalElementClassesToBeExtrapolated;
//  int            transformed;
//  int            xSymm;           
//  int            ySymm;      
//  int            odbStepNumber;   
//  bool           flattenerRenumbered;
//  char*          odoFileName;
//  char*          odbFileName;
//  char*          partFileName;
//  bool           hasStressResult;
//  double         rotationOperator[9];
//
//  /* Part instances */
//  mapPartInstance* partInstance;
//  int numPartInstances;
//
//  int regionMapOrdinal;
//
//  /* Node-point database stuff */
//  int* dbndNodeNumber;
//
//  /* Database References */
//  int         adbIndex;
//  ElementDb*  adb;
//  int         adbIndex_extrapolated;
//  ElementDb*  adb_extrapolated;
//  bcu_HshLstInt* elementNumHashTable;
//
//  /* Workspace for nodal quantities */
//  double* solutionRate;
//  double* porePressure;
//
//  /* Field variables */
//  double* fieldVariables;
//  int _numFV;
//  int _numPorePressure;
//  int _numNodeTemp;
//  int _numMaterialTemp;
//  int _numSolutionRateDof;
//
//  /* Methods */
//  void DefineModel(const char* modelName);
//  void DefineModelFromDDB();
//  void DefinePriorSolutionRates();
//  void DefinePriorFieldVariables();
//  void DefineNewSolutionRates();
//  void AllocateForNodeState();
//  void DefinePriorNodeState();
//  void DefineNodeState();
//  void DefineNodeStateFromDDB();
//  void CreateExtrapolatedVarBlocks();
//  void CreateElementHashTable();
//  int HasNodeTemperature();
//  int HasFV();
//  int NumFV() {return _numFV;}
//  int Ntemper() {return _numNodeTemp;}
//  int HasSolutionRate();
//  int HasPorePressure();
//  int AnyMessages() const;
//  void ReconcileNodeState(mapModel& priorModel);
//  void DeactivateNodeState(int variable);
//  void StateDatFileOutput(mapModel& priorModel, 
//                          const double* transform, 
//                          const double* transformTranslation,
//                          const double* transformPointA,
//                          const double* transformPointB,
//                          const double transformRotation);
//  void TempDatFileOutput(mapModel& priorModel,
//                         const mapMethod& remapMethod);
//  void Extrapolate();
//  mapElementClass** CandidateClasses(mapElementClass& newClass);
//  mapPartInstance* GetPartInstance(const int index) {return &partInstance[index];}
//  Element* GetElement(const ElementDb* adb, const int userElementNumber);
//  void SetPartInstances(const int numInstance);
//  int HasHyperelasticMaterial();
//  void ReadOldSolutionRate();
//  void ReadOldPorePressure();
//  void ReadStressResults();
//  void CharacterizeModel();
//  void ReadOldFieldVariables();
//  void ReadOldModelChangeStatus();
//  void ClassifyMapping(mapModel& priorModel);
//  void Diagnostics() const;
//  void ReportStepAndInc() const;
//  int StepUsed() {return step;}
//  int IncrementUsed() {return increment;}
//  int NumPI() const {return numPartInstances;}
//  int NumDim() const {return numDim;}
//  void Transform(double* coordinate, 
//                 const double* transform, 
//                 const double* transformTranslation,
//                 const double* transformPointA,
//                 const double* transformPointB,
//                 const double transformRotation);
//
//  /* Debug print */
//  void Print() const;
//  void DebugOutput(mapModelDebug type);
//
//  mapPartInstance* PartInstance(int index) {return &partInstance[index];}
//};

#endif  /* MAPMODELC_h */

