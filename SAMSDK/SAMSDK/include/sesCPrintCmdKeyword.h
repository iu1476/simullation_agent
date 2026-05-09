
#ifndef sesCPrintCmdKeyword_h
#define sesCPrintCmdKeyword_h

//
// Begin Local Includes
//
#include <sesCSesKeyword.h>


// Print related objects or commands available from session

#define  sesC_printToFileCmdKwd    "printToFile"
#define  sesC_printToPrinterCmdKwd "printToPrinter"
#define  sesC_printOptionsKwd      "printOptions"
#define  sesC_psOptionsKwd         "psOptions"
#define  sesC_epsOptionsKwd        "epsOptions"
#define  sesC_pngOptionsKwd        "pngOptions"
#define  sesC_svgOptionsKwd        "svgOptions"
#define  sesC_tiffOptionsKwd       "tiffOptions"
#define  sesC_pageSetupOptionsKwd  "pageSetupOptions"
#define  sesC_writeVrmlFileCmdKwd  "writeVrmlFile"
#define  sesC_write3DXMLFileCmdKwd  "write3DXMLFile"


// arguments to the commands or commands within the objects above

// ... printOptions

#define  sesC_printOptions_printCommandKwd        "printCommand"
#define  sesC_printOptions_viewportDecorationsKwd "vpDecorations"
#define  sesC_printOptions_viewportBackgroundKwd  "vpBackground"
#define  sesC_printOptions_viewportCompassKwd     "compass"
#define  sesC_printOptions_renditionKwd           "rendition"
#define  sesC_printOptions_delFilesKwd            "deleteTemporaryFiles"
#define  sesC_printOptions_256ColorKwd            "reduceColors"
#define  sesC_printOptions_unitsKwd               "units"

// ... epsOptions, psOptions, tifOptions, pngOptions, svgOptions arguments

#define sesC_epsOptions_imageSizeKwd       "imageSize"
#define sesC_epsOptions_unitsKwd           sesC_printOptions_unitsKwd
#define sesC_epsOptions_resolutionKwd      "resolution"
#define sesC_epsOptions_fontTypeKwd        "fontType"
#define sesC_epsOptions_imageFormatKwd     "imageFormat"
#define sesC_epsOptions_shadingQualityKwd  "shadingQuality"

#define sesC_psOptions_paperSizeKwd      "paperSize"
#define sesC_psOptions_topMarginKwd      "topMargin"
#define sesC_psOptions_bottomMarginKwd   "bottomMargin"
#define sesC_psOptions_leftMarginKwd     "leftMargin"
#define sesC_psOptions_rightMarginKwd    "rightMargin"
#define sesC_psOptions_orientationKwd    "orientation"
#define sesC_psOptions_logoKwd           "logo"
#define sesC_psOptions_dateKwd           "date"
#define sesC_psOptions_resolutionKwd     sesC_epsOptions_resolutionKwd
#define sesC_psOptions_fontTypeKwd       sesC_epsOptions_fontTypeKwd
#define sesC_psOptions_imageFormatKwd    sesC_epsOptions_imageFormatKwd
#define sesC_psOptions_shadingQualityKwd sesC_epsOptions_shadingQualityKwd  

#define sesC_pngOptions_imageSizeKwd    sesC_epsOptions_imageSizeKwd

#define sesC_tiffOptions_imageSizeKwd   sesC_epsOptions_imageSizeKwd

#define sesC_svgOptions_imageSizeKwd    sesC_epsOptions_imageSizeKwd

// ... printToPrinter or printToFile

#define  sesC_printToFile_FileNameKwd      "fileName"
#define  sesC_printToFile_FormatKwd        "format"

#define  sesC_printToPrinter_CommandKwd    "printCommand"
#define  sesC_printToPrinter_NumCopiesKwd  "numCopies"
#define  sesC_printToPrinter_qualityKwd    "quality"

#define  sesC_printTo_CanvasObjectsKwd     "canvasObjects"

#define  sesC_printCompressionKwd     "compression"

#define  sesC_VRMLAnimationKwd     "Vrml\tAnimation"

enum sesCMovieFormatEnm
{
    sesC_AVI = 0,
    sesC_QuickTime,
    sesC_VRMLAnimation,
    sesC_CompressedVRMLAnimation,
    sesC_UnknownMovieFormat
};


#endif
