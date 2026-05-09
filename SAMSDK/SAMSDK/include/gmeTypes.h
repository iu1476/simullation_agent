/* -*- mode: c++ -*- */
#ifndef gmeTypes_h
#define gmeTypes_h

// Begin local includes


typedef enum
{
    gme_ADC,             // Angular Deviation Criteria
    gme_SAC,             // Small Angle Criteria
    gme_LAC,             // Large Angle Criteria
    gme_ARC,             // Aspect Ratio Criteria
    gme_SFC,             // Shape Factor Criteria
    gme_SolverChecks,    // solver checks
    gme_GDC,             // Geometric Deviation criteria
    gme_ShortestEdge,    // Shortest element edge
    gme_LongestEdge,     // Longest element edge
    gme_TimeIncrement,   // Stable time increment (for /Explicit)
    gme_MaxFrequency,    // Max allowable frequency (for /Standard)
    gme_AAC              // All Available Criteria
} gmeMQMType;


enum gmeBasicElementShape
{
    gme_UnknownShape = 0,
    gme_HexShape,
    gme_TetShape,
    gme_WedgeShape,
    gme_QuadShape,
    gme_TriShape,
    gme_LineShape,
    gme_PointShape
};

enum gmeFlipType {
    gme_Normal = 1,
    gme_Tangent
};

enum gmeMergeNodesEnm
{
    gme_MergeBndrNodes = 0,
    gme_MergeAllNodes,
    gme_MergeNoNodes
};

enum gmeDegenerateElemTypeEnm
{
    gme_RepeatedNodes = 0,
    gme_DuplicateNodes
};

enum gmeOffsetOrient
{
    gme_OffsetPosDir = 0, // Solid surf offset can only be +ve
    gme_OffsetNegDir,
    gme_OffsetSymmDir
};

enum gmeOffsetType
{
    gme_OffsetAsSolid = 0,
    gme_OffsetAsShell
};

#endif  // #ifdef gme_Types_h