/* -*- mode: c++ -*- */
#ifndef prbCCmdKeyword_h
#define prbCCmdKeyword_h

//
// SECTION: Probe Object paths
//
#define prbCProbeOptionsPath          "probeOptions"
#define prbCDefProbeOptionsPath       "defaultProbeOptions"
#define prbCProbeReportPath           "probeReport"
#define prbCDefProbeReportPath        "defaultProbeReport"
#define prbCCurrentProbeValuesPath    "currentProbeValues"
#define prbCSelectedProbeValuesPath   "selectedProbeValues"
#define prbCProbeSwitchCmd            "switchInteractive"
#define prbCProbeKeyinCmd             "probeKeyin"
#define prbCLastValueValidKwd         "lastValueValid"

//
// SECTION: Probe Options keywords
//
#define prbCProbeObjectKwd            "probeObject"
#define prbCProbeEntityKwd            "probeEntity"
#define prbCProbeOutputPosKwd         "probeOutputPosition"
#define prbCProbeOutputPosAvailKwd    "probeOutputPositionsAvailable"
#define prbCPartInstanceKwd           "partInstance"
#define prbCElementIdKwd              "elementId"
#define prbCElementTypeKwd            "elementType"
#define prbCElementConnectivityKwd    "elementConnectivity"
#define prbCElementFieldResultsKwd    "elementFieldResults"
#define prbCNodeIdKwd                 "nodeId"
#define prbCBaseCoordinatesKwd        "baseCoordinates"
#define prbCDeformedCoordinatesKwd    "deformedCoordinates"
#define prbCAttachedElementsKwd       "attachedElements"
#define prbCNodeFieldResultsKwd       "nodeFieldResults"
#define prbCIsFieldOutputAvailableKwd "isFieldOutputAvailable"

#define prbCLegendKwd                 "legend"
#define prbCXValueKwd                 "xValue"
#define prbCYValueKwd                 "yValue"
#define prbCSeqIdKwd                  "sequenceID"
#define prbCInterpolateXyKwd          "interpolateXy"

#define prbC_VariableLabelKwd           "probeVariableLabel"

//
// SECTION: Probe Report Options keywords
// 
#define prbCFileNameKwd              "fileName"
#define prbCAppendToFileKwd          "append"
#define prbCColumnLayoutKwd          "layout"
#define prbCNumColumnsKwd            "numColumns"
#define prbCNumDigitsKwd             "numDigits"
#define prbCPageWidthKwd             "pageWidth"
#define prbCNumFormatKwd             "numFormat"
#define prbCPrintTotalKwd            "printTotal"
#define prbCPrintMinMaxKwd           "printMinMax"
#define prbCFieldOutputAvailableKwd  "fieldOutputAvailable"

//
// SECTION: Probe Values keywords
//
#define prbCClearValuesKwd  "clearValues"
#define prbCUndoKwd         "undo"
#define prbCWriteValuesKwd  "writeValuesToFile"
#define prbCValuesKwd       "values"
#define prbCLengthKwd       "length"
#define prbCLastValuesKwd   "lastValues"
#define prbCRowsKwd         "rows"
#define prbCSortKwd         "sort"
#define prbCSortItemKwd     "sortItem"
#define prbCSortOrderKwd    "sortOrder"

//
// SECTION: Table column heading
//
#define prbCPartIdHeader            "Part Instance"
#define prbCNodeIdHeader            "Node ID"
#define prbCBaseCoordHeader         "Orig. Coords"
#define prbCDefCoordHeader          "Def. Coords"
#define prbCAttachedElemsHeader     "Elements"
#define prbCElementIdHeader         "Element ID"
#define prbCElementTypeHeader       "Type"
#define prbCConnectivityHeader      "Nodes"
#define prbCFieldOutputHeader       "Field Output"
#define prbCCurveLegendHeader       "Legend"
#define prbCXCoordHeader            "X"
#define prbCYCoordHeader            "Y"
#define prbCSequenceHeader          "Sequence ID"

#define prbCNoneHeader              "None"   // for sorting

//
// SECTION: columns for different probe objects
//

#define prbCProbeElementReqCols   3 // PART_ID_ACTIVATION: Make this 3
#define prbCProbeElementOptCols   2

#define prbCProbeNodeReqCols      2 // PART_ID_ACTIVATION: Make this 2
#define prbCProbeNodeOptCols      4
#define prbCProbeNodeCols2and3    3 // col 2 and 3, base and deformed coord
                                       // are actually worth 3 cols each, X, Y,
                                       // and Z.

#define prbCProbeXyReqCols        4
#define prbCProbeXyOptCols        0

#endif // prbCCmdKeyword_h
