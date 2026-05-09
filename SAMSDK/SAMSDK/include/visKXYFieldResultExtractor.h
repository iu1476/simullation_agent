/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKXYFieldResultExtractor.h
// 
// Description:
//
//     This class is responsible for the extraction
//     of xy data from field data using a model
//     state approach. 
//
// Author: Francisco Rosa
// 
//

#ifndef visKXYFieldResultExtractor_h
#define visKXYFieldResultExtractor_h

//
// Begin Local Includes
//
#include <omuPrimTuple.h>
#include <omuPrimStrDictionary.h>

#include <odiCEnums.h>
#include <utfResEnum.h>

#include <visCEnums.h>
#include <odmVariable.h>
#include <odmVectorSetContainer.h>

#include <pxyKToolset.h>
#include <QString>
//
// Forward Declarations
//
class  bmeElementClass;
class  odiKModel;
class  odmModel;
class  expLeaf;
class  visKSceneControl;
class  dgtKLeafState;

//
// Class definition
//
class visKXYFieldResultExtractor  
{
public:
    void ExtractVarResults(
	omuPrimTuple &varTuple,
	const odiKModel &model,
	bool useActiveFrames,
	const cowListInt& validSteps,
	int frameFrequency,
	resOutputPositionEnm outPos,
	resComplexDisplayEnm numForm,
	double cplxAngle,
        expLeaf *itemsLeaf,
        bool isTemp,
        pxyKCurveDataList &xyDataList );

    //add by wyf
    void ExtractOdbVarResults(
        omuPrimTuple& varTuple,
        const odbOdb& odb,
        bool useActiveFrames,
        const cowListInt& validSteps,
        int frameFrequency,
        resOutputPositionEnm outPos,
        resComplexDisplayEnm numForm,
        double cplxAngle,
        expLeaf* itemsLeaf,
        bool isTemp,
        pxyKCurveDataList& xyDataList);
    visKXYFieldResultExtractor();
    ~visKXYFieldResultExtractor();

private:
    // Auxiliar methods for xy data extraction from field data
    void CalculateDdbStepMaxFrameNumber(const odmModel *odmModel);

    void CompleteVarRef(
	odmVariableRef &varRef,
	bool avgDispOnly,
	odmRegionKeyRef &rgnKeyRef,
	odmAveragingRegionsEnm rgnType,
	int numInst,
	const omiBlkBitVect &activeInstances, 
	bmeFEMListSet **activeItems,
	resOutputPositionEnm outPos,
	resComplexDisplayEnm numForm,
	double complexAngle );

    void SetXYDataFields (
        const QString &instanceName,
	const QString &mapEntryLabel,
	int itemId,
	const odiKMesh &mesh,
        QString &xyName,
        QString &posDesc );

    void SetXYDataFields (
        const odiKModel &model,
        odmModel *odmModel,
        const QString &instanceName,
	const QString &mapEntryLabel,
	int itemId,
	int posId,
	resOutputPositionEnm outPos,
	const odiKMesh &mesh,
	const bmeElementClass *classObj,
        bool isAssyInst,
        QString &xyName,
        QString &posDesc );

    bool IsMovingCsys() const;

    void ExtractNodeVarResults(omuPrimTuple &varTuple,
                               const odiKModel &model,
                               visKSceneControl *control,
                               odmModel *odmModel,
                               resComplexDisplayEnm numForm,
                               double complexAngle,
                               bool isTemp,
                               pxyKCurveDataList &xyDataList);
    void ExtractElemVarResults(omuPrimTuple &varTuple,
                               const odiKModel &model,
                               visKSceneControl *control,
                               odmModel *odmModel,
                               resOutputPositionEnm outPos,
                               resComplexDisplayEnm numForm,
                               double complexAngle,
                               bool isTemp,
                               pxyKCurveDataList &xyDataList);

    // members
    int m_numSteps, m_numInst; //0,4
    int m_maxFrameNumb, m_frameFrequency;//8,12
    omiBlkBitVect **m_activeStepFrames;//16
    omiBlkBitVect m_stepMask; //24
    dgtKLeafState **m_leafStates; //72
};

#endif  // #ifdef visKXYFieldResultExtractor_h
