/* -*- mode: c++ -*- */
#ifndef odiKUtils_h
#define odiKUtils_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <cowListString.h>
#include <utfResEnum.h>
#include <cowListInt.h>

#include <odiKTypes.h>

//
// SECTION: Forward declarations
//

// Temporary data storage

int* odiKFaceNodeList();
int* odiKEdgeNodeList();

class odiKUtils
{
public:

    //////////////////////
    // Basic utilities
    // TODO: These need to migrate to the infrastructure
    static int PointType(QString& str);

    static QString MapInvEnumToString(resInvariantEnm ddbInvEnm);

    static QString BuildKeyFromList(cowListString& list);
};

#endif  // #ifdef odiKUtils_h