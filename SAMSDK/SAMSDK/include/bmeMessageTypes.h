/* -*- mode: c++ -*- */
#ifndef bmeMessageTypes_h
#define bmeMessageTypes_h


//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <QString>
//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class bmeMessageTypes
{
public:

    // Given when the computation of edge list exceeds the maximum
    // number of allowed elements.
    // Triggers an Error.
    static void ErrorExceededMaxElNumberEdgeList();

    // Given when the computation of face list exceeds the maximum
    // number of allowed elements.
    // Triggers an Error.
    static void ErrorExceededMaxElNumberFaceList();

    // Given when an unsupported element type is found.
    // Triggers an Error.
    static void ErrorUnsupportedElementType(
        const QString elemTypeLabel);

    // Triggers an Error.
    static void ErrorInvalidUserElLabel();
    static void ErrorInvalidUserNodeLabel();

    // Information of external faces computation.
    // Sets a Milestone.
    static void MilestoneComputingExternalFaces();

    // Information of external edges computation.
    // Sets a Milestone.
    static void MilestoneComputingExternalEdge();

    // Information of face normals computation.
    // Sets a Milestone.
    static void MilestoneComputingFaceNormals();

    // Issues a Warning.
    static void WarningEdgeComputationForNode(
        const int nodeNumber);

    // Given when number of additional edges dropped below zero.
    // Issues a Warning.
    static void WarningAddEdgesLessZero();

    // Issues a Warning.
    static void WarningFaceComputationForNode(
        const int nodeNumber);

    // To clear WIP
    static void ClearMilestone();

private:
};

#endif // #ifndef bmeMessageTypes_h