/*   -*- mode: c++ -*-   */
#ifndef korCOdbRequest_h
#define korCOdbRequest_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCOdbRequest.h
//
// Description:
//

// Includes

// Begin local includes

#include <clsxoList.h>
#include <clsxpListInt.h>
#include <clsxp1DArrayListString.h>
#include <clsxpListString.h>

#include <typTypeTag.h>
#include <omuPrimEnum.h>
#include <rgnCRegion.h>
#include <korCDomainTypes.h>

#include <cowList.h>

// Forward declarations

// Class definition

class korCOdbRequest
{
public:

    korCOdbRequest();
    ~korCOdbRequest();

    korCOdbRequest* Copy() const;

    // Enum 
    enum ModelEnm { MODEL, ASSEMBLY_SET };
    enum TypeEnm { FREQUENCY, NUMBER_INTERVALS, TIME_INTERVAL, MODES, TIME_POINT };
    enum AllModesEnm { ALL, LIST_OF_MODES };
    enum EveryTimeIncrementEnm { EVERY_TIME_INCREMENT, TIME_INTERVAL_VALUE };
    enum RebarEnm { EXCLUDE, INCLUDE, ONLY };
    enum korCPreselectAllEnm { korCOdb_VARIABLE_LIST, korCOdb_PRESELECT, korCOdb_ALL };

    // Methods

    bool EqualFrequency(const korCOdbRequest&) const;
    korCDomainTypeEnm DomainType() const;

    // Data members

    // Members related to domains
    rgnCRegion region; // 0
    QString boltLoad; // 120, 15; 128, 16
    clsxp1DArrayListString connectors; // 168
    clsxp1DArrayListString interactions; // 216
    QString integratedOutputSection; // 264, 33; 272, 34
    QString fasteners; // 280, 35; 288, 36
    clsxp1DArrayListString springs; // 312
    clsxp1DArrayListString layupNames; // 360

    RebarEnm rebar; // 408, 102
    korCPreselectAllEnm variablesType; // 412, 103
    clsxpListString identifiers; // 416
    clsxpListInt sectionPoints; // 456

    // "Frequency" data members
    TypeEnm type; // 496, 124
    int frequency; // 500, 125
    int numberIntervals; // 504, 126
    double timeInterval; // 512, 64
    clsxpListInt modes; // 520
    bool timeMarks; // 560
    bool directions; // 561
    bool sensor; // 563
    bool useGlobal; // 564
    bool useXFEM; // 565
    QString filter; // 568, 71; 576, 72
    QString timePoint; // 584, 73; 592, 74
    QString sortingTag; // 600, 75; 608, 76
};

typedef omuPrimEnum<korCOdbRequest::ModelEnm, 1> korCOdbModelConst;
typedef omuPrimEnum<korCOdbRequest::TypeEnm, 1> korCOdbRequestTypeConst;
typedef omuPrimEnum<korCOdbRequest::AllModesEnm, 1> korCOdbAllModesConst;
typedef omuPrimEnum<korCOdbRequest::EveryTimeIncrementEnm, 1> korCOdbEveryTimeIncrementConst;
typedef omuPrimEnum<korCOdbRequest::RebarEnm, 1> korCOdbRebarConst;

bool operator==(const korCOdbRequest&, const korCOdbRequest&);
bool operator<(const korCOdbRequest&, const korCOdbRequest&);
bool operator!=(const korCOdbRequest&, const korCOdbRequest&);


///////////////////////////////////////////////////////////////////////////////
//
// ODB Request container class
//

COWLIST_ITER_DECL(korCOdbRequest, korCListOdbRequest);

#endif /* korCOdbRequest_h */