///////////////////////////////////////////////////////////////////////////////
#ifndef gdrTypes_h
#define gdrTypes_h

//
// SECTION: Includes
//

// begin local includes

//
// SECTION: Enums
//

enum gdrRenderMode
{
    // These are the specific rendering modes
    // DEVNOTE:  Do NOT change the order of these modes!
    gdr_RenderSketch = 0,   // Overlay (real or derived)
    gdr_RenderWire = 1,
    gdr_RenderDraft = 1,   // Ideal is to remove this
    gdr_RenderPaint = 2,   // Ideal is to remove this
    gdr_RenderHidden = 2,
    gdr_RenderFlat,
    gdr_RenderFlatShade,    // Faceted lighting
    gdr_RenderSmooth,

    // All values below gdr_RenderModeMask can be mixed
    // with any value above.
    gdr_RenderModeMask = 0x0000000f,

    // These are the possible modifiers to the rendering mode	    
    gdr_RenderIdMap = 0x00000010,	// <== Used by Probe
    gdr_RenderSelect = 0x00000020	// <== Used for selection
    // gdr_NextFlag    = 0x00000040
};


enum gdrSpecularMode
{
    gdr_SpecularWhite = 0,        // Specular is white
    gdr_SpecularBright, // (Default) Specular is brighter version of diffuse
    gdr_SpecularBlack,            // Specular is black (no specular)
    gdr_SpecularDiffuse           // Specular is current diffuse color
    // The specular modes Bright and Diffuse cannot be honored when
    // drawing with vertex arrays with the color array enabled unless
    // vertex arrays or hardware acceleration are turned off.
};


// Do not change order or start.
enum gdrFacetModeEnum
{
    gdr_FacetPoint = 0,
    gdr_FacetWire,
    gdr_FacetFill	// Default
};

// Enumerations for VertexArrays

// Do not change order or start.
enum gdrGLDataEnum
{
    gdr_GLByte = 0,
    gdr_GLuByte,
    gdr_GLShort,
    gdr_GLuShort,
    gdr_GLInt,
    gdr_GLuInt,
    gdr_GLFloat,
    gdr_GL2Byte,
    gdr_GL3Byte,
    gdr_GL4Byte,
    gdr_GLDouble
};

// Do not change order or start.
enum gdrGLArrayEnum
{
    gdr_GLVertexArray = 0,
    gdr_GLNormalArray,
    gdr_GLColorArray,
    gdr_GLIndexArray,
    gdr_GLTexCoordArray,
    gdr_GLEdgeFlagArray
};

enum gdrPositionEnum
{
    gdr_LowerLeft = 0,
    gdr_LowerCenter,
    gdr_LowerRight,
    gdr_CenterRight,
    gdr_UpperRight,
    gdr_UpperCenter,
    gdr_UpperLeft,
    gdr_CenterLeft,
    gdr_CenterCenter,
    gdr_Default
};

// Enumerations for 1D/2D Texture
enum gdrGLTextureDimEnum
{
    gdr_GL1DTexture = 1,
    gdr_GL2DTexture
};

#endif