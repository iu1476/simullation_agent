/* -*- mode: c++ -*- */
#ifndef ifrInputFileIntObj_h
#define ifrInputFileIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrInputFileIntObj
// 
// Description:  Provide python interface to the parsed input file.
//

// Begin Local Includes

#include <inpCoord.h>
#include <inpElement.h>
#include <inpInputFile.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>
#include <inpTransformationMap.h>
#include <omuInterfaceObj.h>

// Forward declarations

// Class definition

class ifrInputFileIntObj : public omuInterfaceObj
{
public:

    ifrInputFileIntObj(const omuShortcut&,
        const inpInputFile& processedInputFile);
    virtual ~ifrInputFileIntObj();

    static const char* TypeName();      // Used for dynamic typing.
    omuPrimitive* GetKeywords() const; // Return IntObj for keyword sequence
    omuPrimitive* IsParameterized() const; // Return IntObj for keyword sequence

    virtual omuPrimitive* Copy() const;

    const QString& GetInputFileName() const { return m_inputFileName; }
    const inpKeywordList& GetKeywordList() const { return keywords; }

private:

    bool m_isParameterized;
    QString m_inputFileName;

    inpKeywordList keywords;
    inpMSetMap partNsets;
    inpMSetMap partElsets;
    inpMSetMap assemblyNsets;
    inpMSetMap assemblyElsets;
    inpCoordMap partNodeMap;
    inpCoordMap assemblyNodeMap;
    inpElementMap partElemMap;
    inpElementMap assemblyElemMap;
    inpMSurfaceMap partSurfaces;
    inpMSurfaceMap assemblySurfaces;

    // map between instance label and its transformation matrix, these matrices
    // are formed in inpAssemblyNodeVisitor::VisitInstance(...)
    inpTransformationMap assemblyTransformations;
};


#endif  // #ifdef ifrInputFileIntObj_h