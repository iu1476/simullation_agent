#ifndef rgnKTypes_h
#define rgnKTypes_h

// Begin local includes

//
// Constants
//
enum rgnKDoRefreshEnm
{
    rgnK_NoRefresh,     // client is responsible for highlighting refreshes
    rgnK_Refresh        // region step interface will perform refreshes
};

enum rgnKSurfaceSideColorCode
{
    rgnK_SurfSideMagenta = 0,    // gdy_POS_SURF
    rgnK_SurfSideYellow,         // gdy_NEG_SURF
    rgnK_SurfSideBoth            // gdy_DOUBLESIDED_SURF
}; 

enum rgnKSurfaceEndColorCode
{
    rgnK_SurfEndMagenta = 1,     // gdy_END1_SURF
    rgnK_SurfEndYellow,          // gdy_END2_SURF
    rgnK_SurfEndCircumferential  // gdy_CIRCUM_SURF
}; 


#endif  // #ifdef rgnKTypes_h
