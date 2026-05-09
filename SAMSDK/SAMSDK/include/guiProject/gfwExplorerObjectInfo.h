// -*- mode: c++ -*- 
#ifndef gfwExplorerObjectInfo_h
#define gfwExplorerObjectInfo_h

// Begin local includes
#include <cowListString.h>

class QIcon;

/// This structure contains hints for the desired appearance
/// of the GUI elements representing nodes in the object model tree.
struct gfwExplorerObjectInfo
{
    QString name;            ///< 0, 0; 8, 1 Object name in the object model.
    QString actionArgument;  ///< 16, 2; 24, 3 Argument to pass to management functions, such as "Edit";
                                ///< may in some cases be different from 'name'.

    QString text;            ///< 32, 4; 40, 5 Text shown in the tree for this object.
    QIcon* icon;            ///< 48, 6 Icon shown before text in the tree.

    cowListString data; ///< 56 Client-specific data interpreted by the fragment.
    QString tipText;         ///< 88, 11; 96, 12 Text for the tooltip.
    int        fontHint;        ///< 104, 23 Font style: combination of FONT_xxx enums (see afxW_AFXFonts.h)

    bool       current;         ///< 108 Indicates that the item is part of the current context.
    bool       createExpanded;  ///< 109 Indicates that the item should be created in an expanded state.

    /// Constructor.
    gfwExplorerObjectInfo();
};

COWLIST_ITER_DECL(gfwExplorerObjectInfo, gfwListExplorerObjectInfo);


/// Info object for singleton members (such as rootAssembly)
struct gfwSingletonInfo
{
    QIcon* icon;            ///< Icon shown before text in the tree.
    QString text;            ///< Text shown in the tree for this object.
    QString tipText;         ///< Text for the tooltip.
    QString actionArgument;  ///< Argument to pass to management functions.
    int        fontHint;        ///< Font style: combination of FONT_xxx enums (see afxW_AFXFonts.h)
    bool       current;         ///< Indicates that the item is part of the current context.

    /// Constructor.
    gfwSingletonInfo();
};

#endif   // #ifdef gfwExplorerObjectInfo_h