///////////////////////////////////////////////////////////////////////////////
//
// cnvKGraphicsOptionsIntObj.h
//
//

#ifndef cnvKGraphicsOptionsIntObj_h
#define cnvKGraphicsOptionsIntObj_h


// Begin Local Includes

#include <omuInterfaceObj.h>


// Forward declarations

class omuPrimitive;
class sesCGraphicsOptions;
class QColor;

//
// Class definition
//

class cnvKGraphicsOptionsIntObj : public  omuInterfaceObj
{
public:
    enum GraphicsOptionsEnum { DefaultGraphicsOptions, CurrentGraphicsOptions };

    //cnvKGraphicsOptionsIntObj( const omuShortcut &, GraphicsOptionsEnum );
	cnvKGraphicsOptionsIntObj(const omuShortcut &);
    ~cnvKGraphicsOptionsIntObj();

    static const char *  TypeName();
                            // Used for dynamic typing.

    // Methods
    omuPrimitive * SetValues( omuArguments & );

    // Members
    omuPrimitive * GetDriver();
    omuPrimitive * GetDoubleBuffer();
    omuPrimitive * GetAntiAlias();
    omuPrimitive * GetBackfaceCulling();
    omuPrimitive * GetSWBackfaceCulling();
    omuPrimitive * GetUserVisualId();
    omuPrimitive * GetUserPrintVisualId();
    omuPrimitive * GetDispLst();
    omuPrimitive * GetTextures();
    omuPrimitive * GetPrintTextures();
    omuPrimitive * GetHighlightMethod();
    omuPrimitive * GetHighlightMethodHint();
    omuPrimitive * GetBackingStore();
    omuPrimitive * GetSortTranslucentFaces();
    omuPrimitive * GetDragMode();
    omuPrimitive * GetTranslucencyMode();
    omuPrimitive * GetTranslucencyStyle();
    omuPrimitive * GetTranslucencyLayers();
    omuPrimitive * GetAutoFit();
    omuPrimitive * GetAutoFitDspGrps();

    omuPrimitive * GetPolygonOffsetConstant();
    omuPrimitive * GetPolygonOffsetSlope();
    omuPrimitive * GetPrintPolygonOffsetConstant();
    omuPrimitive * GetPrintPolygonOffsetSlope();
    omuPrimitive * GetViewManipDLThreshold();
    omuPrimitive * GetVertexArrays();
    omuPrimitive * GetVertexArraysInDLs();

    omuPrimitive * GetHardwareAcceleration();
    omuPrimitive * GetAccelerateOffScreen();
    omuPrimitive * GetHardwareOverlayAvailable();
    omuPrimitive * GetHardwareOverlay();
    omuPrimitive * GetShadersAvailable();

    omuPrimitive * GetBackgroundStyle();
    omuPrimitive * GetBackgroundColor();
    omuPrimitive * GetBackgroundBottomColor();
    omuPrimitive * GetBackgroundOverride();

    omuPrimitive * GetMinFontSize();
    omuPrimitive * GetAntiAliasMinWidth();

    // Private performace reporting
    omuPrimitive * GetShowFramesPerSecond();
    omuPrimitive * GetShowMetricsOnScreen();
    omuPrimitive * GetShowMetricsToStdout();
    omuPrimitive * GetShowPrimitivesPerFrame();
    omuPrimitive * GetShowPrimitivesPerSecond();
    omuPrimitive * GetShowSecondsPerFrame();

    // Obsolete
    omuPrimitive * GetStencilBuffer();

    // members that are read only after startup
    omuPrimitive * GetDirectRendering();

    virtual omuPrimitive  * Copy () const;

private:
    const sesCGraphicsOptions & GetGraphicsOptions() const;
            // Retrieves the graphics options to which this interface object
            // is attached

    GraphicsOptionsEnum m_eWhichGraphicsOptions;
};

#endif  // #ifdef cnvKGraphicsOptionsIntObj_h
