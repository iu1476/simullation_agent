/* -*- mode: c++ -*- */
#ifndef sesCCanvasEnums_h
#define sesCCanvasEnums_h

enum sesCHardCopyColorEnm
{
    sesC_BW = 0,
    sesC_Greyscale,
    sesC_Color
};

enum sesCHardCopyFormatEnm
{
    sesC_Ps = 0,
    sesC_Eps,
    sesC_Tiff,
    sesC_Png,
    sesC_Emf,    // Windows Enhanced Metafile (NYI)
    sesC_Rgb,	 // For internal use (during animation rendering).
    sesC_PrintDc, // For internal use (during native printing).
    sesC_Vrml,
    sesC_Svg,     // Scalable Vector Graphics
    sesC_3DXML	  // 3dXML
        // NOTE:
    // Internal use enums should not, and currently are not,
    // exported to Python (the other values are exported in
    // ses/com/impl/sesC_SymConst.C; see file for details)
};

enum sesCHardCopyResolutionEnm {
    sesC_DpiScreen = 0,
    sesC_Dpi75 = 75,
    sesC_Dpi150 = 150,
    sesC_Dpi300 = 300,
    sesC_Dpi450 = 450,
    sesC_Dpi600 = 600,
    sesC_Dpi1200 = 1200
};

enum sesCHardCopyFontTypeEnm {
    sesC_PsAlways = 0,
    sesC_PsIfAvailable,
    sesC_AsDisplayed
};

enum sesCHardCopyDestinationEnm
{
    sesC_Printer = 0,
    sesC_File
};

enum sesCHardCopyOrientationEnm {
    sesC_Portrait = 0,
    sesC_Landscape
};

enum sesCHardCopySizeDefEnm
{
    sesC_PageSetup = 0,
    sesC_Dimension,
    sesC_SizeOnScreen
};

enum sesCHardCopyPaperSizeEnm {
    sesC_Letter = 0,
    sesC_Legal,
    sesC_Ledger,
    sesC_A0,
    sesC_A1,
    sesC_A2,
    sesC_A3,
    sesC_A4,
    sesC_A5
};

enum sesCHardCopyUnitsEnm
{
    sesC_Inches = 0,
    sesC_Mm,
    sesC_Pixels
};

enum sesCHardCopyImageFormatEnm
{
    sesC_Raster,
    sesC_Vector
};

//
// Display Options Enumerations:
//
enum sesCRenderStyleEnm
{
    sesC_Wire = 0,
    sesC_Hidden,
    sesC_Shaded,
    sesC_Filled
};

enum sesCHighlightEnm
{
    sesC_HIGHLIGHT_STIPPLE,
    sesC_HIGHLIGHT_FACETS,
    sesC_HIGHLIGHT_ISO,
    sesC_HIGHLIGHT_NONE
};

enum sesCRefinementEnm
{
    sesC_ExtraCoarse = 0,
    sesC_Coarse,
    sesC_Medium,
    sesC_Fine,
    sesC_ExtraFine
};

enum sesCVisibleEdgesEnm
{
    sesC_All = 0,
    sesC_Exterior,
    sesC_Feature,
    sesC_Free,
    sesC_None
};

enum sesCDisplayModeEnm
{
    sesC_DisplaySingle = 0,
    sesC_DisplayOverlay
};

enum sesCViewManipEnm
{
    sesC_ViewManipAll = 0,
    sesC_ViewManipLayer
};

enum sesCSynchTypeEnm
{
    sesC_ViewManip = 0,
    sesC_PlotState,
    sesC_PlotOptions,
    sesC_Animations,
    sesC_FieldOutput
};

//
// Graphics Options Enumerations:
//

enum sesCDragModeEnm
{
    sesC_AsIs = 0,
    sesC_Fast
};

enum sesCViewBackgroundStyleEnm
{
    sesC_Solid = 0,
    sesC_Gradient
};

//
// Viewport Annotation Options Enumerations:
//

enum sesCTriadLabelsEnm
{
    sesC_Number = 0,
    sesC_XYZ
};

enum sesCSizeDriverEnm {
    sesC_Graphics_Region_Height,
    sesC_Graphics_Region_Width,
    sesC_Graphics_Region_Font
};

enum sesCBackgroundStyleEnm {
    sesC_Graphics_Region_Background_Transparent,
    sesC_Graphics_Region_Background_Match,
    sesC_Graphics_Region_Background_Other
};

enum sesCLegendNumberFormatEnm {
    sesC_Default_Exponential,
    sesC_Fixed,
    sesC_Engr_Exponential
};

//
// Hardware Options Enumerations:
//

enum sesCDriverEnm
{
    sesC_NullDriver = 0,
    sesC_XDriver,
    sesC_GLDriver
};


enum sesCOverlayTypeEnum
{
    sesC_UndefinedOverlay = 0,
    sesC_HardwareOverlay = 1, // obseleted
    sesC_DoubleBufferOverlay = 2,
    sesC_XorOverlay = 4,
    sesC_BlendOverlay = 8
};

enum sesCFarPlaneModeEnm
{
    sesC_Autocompute = 0,
    sesC_Specify = 1
};

enum sesCRotationOptionEnm
{
    sesC_ModelRotation = 0,
    sesC_ScreenRotation,
    sesC_TotalRotation
};

enum sesCMagnifyStyleEnm
{
    sesC_MagnifyAbsolute = 0,
    sesC_MagnifyRelative
};

enum sesCTitleStyleEnm
{
    sesC_Custom = 0,
    sesC_System
};

enum sesCWindowStateEnm
{
    sesC_Normal = 0,
    sesC_Minimized,
    sesC_Maximized
};

#endif  // #ifdef sesC_CanvasEnums_h