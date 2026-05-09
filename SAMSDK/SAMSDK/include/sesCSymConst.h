/* -*- mode: c++ -*- */
#ifndef sesCSymConst_h
#define sesCSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>
#include <omuPrimBool.h>
#include <sesCCanvasEnums.h>
#include <sesCEnums.h>
#include <sesCJournalOptions.h>
#include <sesCOptionsEnums.h>
#include <sesCImageEnums.h>
#include <sesCLightEnums.h>
#include <g3dTypes.h>
#include <omuSymConst.h>

//
// Symbolic Constants 
//

// Print Options:
////////////////
typedef omuPrimEnum<g3dLineThicknessEnum, 1> sesCLineThicknessConst;
typedef omuPrimEnum<g3dLineStyleEnum, 1> sesCLineStyleConst;

typedef omuPrimEnum<sesCHardCopyColorEnm, 1> sesCHardCopyColorConst;
typedef omuPrimEnum<sesCHardCopyFormatEnm, 1> sesCHardCopyFormatConst;
typedef omuPrimEnum<sesCHardCopyDestinationEnm, 1> sesCHardCopyDestinationConst;
typedef omuPrimEnum<sesCHardCopyOrientationEnm, 1> sesCHardCopyOrientationConst;
typedef omuPrimEnum<sesCHardCopySizeDefEnm, 1> sesCHardCopySizeDefConst;

typedef omuPrimEnum<sesCHardCopyResolutionEnm, 1> sesCHardCopyResolutionConst;
typedef omuPrimEnum<sesCHardCopyFontTypeEnm, 1> sesCHardCopyFontTypeConst;

typedef omuPrimEnum<sesCHardCopyPaperSizeEnm, 1> sesCHardCopyPaperSizeConst;
typedef omuPrimEnum<sesCHardCopyUnitsEnm, 1> sesCHardCopyUnitsConst;
typedef omuPrimEnum<sesCHardCopyImageFormatEnm, 1> sesCHardCopyImageFormatConst;

// Display Options:
///////////////////
typedef omuPrimEnum<sesCRenderStyleEnm, 1> 	sesCDisplayRenderStyleConst;
typedef omuPrimEnum<sesCVisibleEdgesEnm, 1>	sesCDisplayVisibleEdgesConst;
typedef omuPrimEnum<sesCDisplayModeEnm, 1> 	sesCDisplayModeConst;
typedef omuPrimEnum<sesCViewManipEnm, 1> 	sesCViewManipConst;
typedef omuPrimEnum<sesCSynchTypeEnm, 1> 	sesCSynchTypeConst;
typedef omuPrimEnum<sesCRefinementEnm, 1> 	sesCDisplayRefinementConst;
typedef omuPrimEnum<sesCHighlightEnm, 1> 	sesCHighlightModeConst;
typedef omuPrimEnum<g3dMarkerEnum, 1>	 	sesCMarkerConst;
typedef omuPrimEnum<g3dMarkerSizeEnum, 1> 	sesCMarkerSizeConst;

// Hardware Options:
////////////////////
typedef omuPrimEnum<sesCDriverEnm, 1> sesCHardwareDriverConst;
typedef omuPrimEnum<sesCOverlayTypeEnum, 1> sesCOverlayTypeConst;

// Graphics Options:
////////////////
typedef omuPrimEnum<sesCDragModeEnm, 1> sesCViewDragModeConst;
typedef omuPrimEnum<sesCViewBackgroundStyleEnm, 1> sesCViewBackgroundStyleConst;

// Viewport Annotation Options:
////////////////
typedef omuPrimEnum<sesCTriadLabelsEnm, 1> sesCViewTriadLabelsConst;
typedef omuPrimEnum<sesCSizeDriverEnm, 1> sesCSizeDriverConst;
typedef omuPrimEnum<sesCBackgroundStyleEnm, 1> sesCBackgroundStyleConst;
typedef omuPrimEnum<sesCLegendNumberFormatEnm, 1> sesCLegendNumberFormatConst;


// View Name
typedef omuPrimEnum<g3dSavedViewIdEnum, 1> sesCViewNameConst;

// View Projection Mode
typedef omuPrimEnum<g3dProjectionEnum, 1> sesCViewProjectionConst;

typedef omuPrimEnum<sesCFarPlaneModeEnm, 1> sesCViewFarPlaneModeConst;
typedef omuPrimEnum<sesCRotationOptionEnm, 1> sesCRotationOptionConst;
typedef omuPrimEnum<sesCMagnifyStyleEnm, 1> sesCMagnifyStyleConst;

// Journaling options
typedef omuPrimEnum<sesCGeometryJournalEnm, 1> sesCGeometryJournalConst;
//formatting Options
 //Hack because uti cannot depend on omu, therfore dummy enum sesCFormatEnum
 //used
typedef omuPrimEnum<sesCFormatEnm, 1> sesCNumericFormatConst;
typedef omuPrimEnum<sesCFormatContextEnm, 1> sesCFormatContextConst;

// Viewport title style options
typedef omuPrimEnum<sesCTitleStyleEnm, 1> sesCTitleStyleConst;

// Viewport window state (restored/maximized/minimized)
typedef omuPrimEnum<sesCWindowStateEnm, 1> sesCWindowStateConst;

// Save Options enums
typedef omuPrimEnum<sesCSaveOptionsDirectoryEnm, 1> sesCSaveOptionsDirectoryConst;

// Color coding options
typedef omuPrimEnum<sesCAttribColorMapTypeEnm, 1> sesCAttribColorMapTypeConst;
typedef omuPrimEnum<sesCColorModeEnm, 1> sesCColorModeEnmConst;

// Image options enums
typedef omuPrimEnum<sesCImagePosMethodEnm, 1> sesCImagePosMethodConst;
typedef omuPrimEnum<sesCImageFitMethodEnm, 1> sesCImageFitMethodConst;

// Light options enums
typedef omuPrimEnum<sesCLightTypeEnm, 1> sesCLightTypeConst;
typedef omuPrimEnum<sesCLightShadingEnm, 1> sesCLightShadingConst;
typedef omuPrimEnum<sesCLightPlacementEnm, 1> sesCLightPlacementConst;
typedef omuPrimEnum<sesCLightingViewpointEnm, 1> sesCLightingViewpointConst;

// View cut rotation axis enums
typedef omuPrimEnum<sesCCutTypeEnm, 1> sesCCutTypeConst;
typedef omuPrimEnum<sesCCutAxisEnm, 1> sesCCutAxisConst;
typedef omuPrimEnum<sesCCutMotionTypeEnm, 1> sesCCutMotionTypeConst;

#endif // #ifdef sesCSymConst_h