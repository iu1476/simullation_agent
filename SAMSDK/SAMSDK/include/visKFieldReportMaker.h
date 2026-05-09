/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKFieldReportMaker.h
//
// Description:  Field Report Processor
//              
// Creation date: 08/04/98
//


#ifndef visKFieldReportMaker_h
#define visKFieldReportMaker_h

//
// Begin Local Includes
//

#include <visCFieldReportEnums.h>
#include <cowListString.h>
#include <cowListUint.h>
#include <omuArguments.h>
#include <omuPrimTuple.h>
#include <omuPrimStrDictionary.h>
#include <odiCEnums.h>
#include <utfResEnum.h>
#include <odmVariable.h>
#include <odiKModelShortcut.h>
#include <utlBtreeString2Ptr.h>

//
// Forward Declaration
//
class visKFieldReportOutputPosition;
class visKDisplayGroupInstanceCat;
class odiCCategorySpec;
class odiCVariableDesc;

//
// Class declaration
//

class visKFieldReportMaker 
{
public:
    visKFieldReportMaker(omuArguments &cmdArguments);
   ~visKFieldReportMaker();

    void WriteFieldReport(omuArguments &args);

private:
    visKFieldReportMaker( const visKFieldReportMaker & );
    visKFieldReportMaker & operator=( const visKFieldReportMaker & );

    void GetVariableDescMap( bool userFlag );
   
    const odiCVariableDesc *IsVariableReportable(const QString &varLabel,
                                                  resOutputPositionEnm outputPos);

    void ProcessSectionPointDict(
        omuPrimTuple &,
        omuPrimStrDictionary &,
        const QString &,
        const odiCVariableDesc &);

    void ProcessRefinementTuple(
        omuPrimTuple &refinementTuple,
        const QString &varLabel,
        resOutputPositionEnm outputPosition,
        const odiCVariableDesc &);

    void AppendToVariableSelectionList(
        QString                      varLabel,
        resOutputPositionEnm           outputPosition,
        resDataTypeEnm                 dataType,
        resStorageTypeEnm              storageType,
        calCVariableRefinementTypeEnm  refinementType,
        QString                      refinementLabel,
        uint                            refinementIndex,
        float                           minClamp,
        float                           maxClamp,
	bool                            isDerived);

    // Caller is responsible for deleting memory of returned object below.

    visKFieldReportOutputPosition* BuildOutputPosition(
        resOutputPositionEnm  outputPos);

    void CleanUp();

private:
    omuArguments                   m_args;  //0
    visKDisplayGroupInstanceCat*   m_dgCat; //8
    resOutputPositionEnm           m_displayOutputPosition; //12
    utlBtreeString2Ptr             m_variableDescMap;
    odmVariableRefList             m_variableSelectionList; //416
    odmVariableRefList             m_surfVarSelectionList;  //448
    odiKModelShortcut              m_modelSC;
    resComplexDisplayEnm           m_numericForm;
    float                           m_complexAngle;
    int                             m_stepIndex;
    int                             m_frameIndex;
    bool                            m_isComplex;

    odiCCategorySpec             **m_catSpecList;
    int                             m_numCatSpec;

};


#endif // End of visKFieldReportMaker_h
