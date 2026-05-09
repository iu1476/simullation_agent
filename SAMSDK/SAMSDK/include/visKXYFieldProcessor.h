/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKXYFieldProcessor.h
// 
// Description:
//
//     This class is responsible for the arguments validation
//     and processing of the xy from field functionality.
//     It is also responsible for the creation of an xy from
//     data field processor and delegation of this extraction
//     to it.
//
// Author: Francisco Rosa
// 
//

#ifndef visKXYFieldProcessor_h
#define visKXYFieldProcessor_h

//
// Begin Local Includes
//
#include <omuPrimTuple.h>
#include <omuPrimStrDictionary.h>

#include <odiKModel.h>
#include <odiCEnums.h>
#include <utfResEnum.h>
#include <odiKBaseInstance.h>

#include <visCEnums.h>
#include <dgbCEnums.h>

#include <pxyKToolset.h>

#include <QString>
//
// Forward Declarations
//
class  omuArguments;
class  expLeaf;

//
// Class definition
//

class visKXYFieldProcessor  
{
public:
    void ExtractXYData(omuArguments &args, bool, pxyKCurveDataList &xyList);

private:
    // Auxiliar methods for xy data extraction from field data
    void ProcessFromFieldArgs(
	omuArguments &args,
	const odiKModel*& model,
	resOutputPositionEnm& outPos,
	omuPrimTuple& varSelTuple,
	cowListInt& validSteps,
	int& frameFrequency,
	dgbCSelectTypeEnm& itemType,
	omuPrimTuple& itemTuple,
	resComplexDisplayEnm &numForm,
	double &complexAngle,
        bool &useActiveFrames);

	// ADD BY WYF
	void ProcessFromOdbFieldArgs(
		omuArguments& args,
		const odbOdb*& odb,
		resOutputPositionEnm& outPos,
		omuPrimTuple& varSelTuple,
		cowListInt& validSteps,
		int& frameFrequency,
		dgbCSelectTypeEnm& itemType,
		omuPrimTuple& itemTuple,
		resComplexDisplayEnm& numForm,
		double& complexAngle,
		bool& useActiveFrames);

    void CheckVarSelectionTupleSyntax(
	omuPrimTuple& varSelTuple );

    void CheckRefinementTupleSyntax(
	omuPrimTuple& refineTuple );

    void CheckSectionDictSyntax(
	omuPrimStrDictionary& sectPtDict );

    void CheckPlyTupleSyntax(
        omuPrimTuple &plyTuple );

    expLeaf *GetItemsLeaf(
	omuPrimTuple& itemTuple,
	dgbCSelectTypeEnm itemType,
	resOutputPositionEnm outPos );
};

#endif  // #ifdef visKXYFieldProcessor_h
