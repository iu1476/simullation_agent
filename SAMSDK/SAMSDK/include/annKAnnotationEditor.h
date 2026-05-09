/* -*- mode: c++ -*- */
#ifndef annKAnnotationEditor_h
#define annKAnnotationEditor_h

//
// Begin local includes
//

#include <gdyNonPageGeomEditor.h>
#include <annKAnnotationHitRecord.h>
#include <annKAnnotationShortcut.h>
#include <uddAnnotationShortcut.h>
#include <annKEnums.h>

#include <cowListInt.h>
#include <cowBtree.h>

#include <modCListPath.h>
#include <omuAtom.h>
#include <omuPrimType.h>
#include <sesCDisplayOptions.h>
#include <gdrTypes.h>
#include <g3dPoint.h>
#include <g3dColor.h>

//
// Forward declarations
//

class annCAnnotation;
class annCText;
class annCArrow;
class annCAnchor;
class annCNamedAnchor;
class annCViewportAnchor;
class annCPoint3DAnchor;

class gdrASelector;
class gdrRenderer;
class gdyDisplayRep;
class g3dXForm;
class g3dCamera;
class gruHitList;

COWLIST_DECL(annCAnnotationCOW, annKListAnnotationCOW);
COWBTREE_DECL(annKAnnotationRef, int, annKMapAnnotationRef2Int);

//
// Class definition
//

class annKAnnotationEditor : public gdyNonPageGeomEditor
{
public:
    annKAnnotationEditor();
    ~annKAnnotationEditor();

    enum Action 
    {
        DRAW,
        HIGHLIGHT,
        HANDLES
    };

    virtual gdyGeomEditor* Copy() const;

    // Type access
    const omuAtom& Type() const;

    // Display interface 
    void Draft(gdrRenderer&) const;
    void Paint(gdrRenderer&) const;
    void ASelect(gdrASelector&) const;
    void DSelect(gdrASelector&) const;
    void Highlight(gdrRenderer&) const;

    void DrawAnnotations( gdrRenderer& ) const;

    // Update display options.
    void UpdateDisplayOptions(const sesCDisplayOptions &);

    // Picking
    void SetHitList( gruHitList *hl );
    void SetSelectedHitsCount( int *hc );
    void ClearSOL();
    void AddSelection( annKAnnotationHitRecord *record );
    int NumSelections() const;
    const annKAnnotationHitRecord &GetSelection( int i ) const;
    void TransferSelections( annKListAnnotationHitRecord *destination );
    void GetSelections( modCListPath *lst );

    // Highlighting
    void HighlightAnnotation( const annKAnnotationRef &ref, int level );
    void UnhighlightAnnotation( const annKAnnotationRef &ref, int level );
    void UnhighlightAll();
    bool IsHighlighted( const annKAnnotationRef &ref, int level ) const;

    // Like highlighting but for temporary annotations.
    void HighlightTemporaryAnnotation( const annCAnnotation &ann );
    void UnhighlightTemporaryAnnotations();

    // Editing
    void SetEditedAnnotation( const annCAnnotation *ann, int detail = annK_DETAIL_WHOLE );
    void SetEditedAnnotation( int index, const annCAnnotation *ann, int detail = annK_DETAIL_WHOLE);
    void SetEditedDetail( int detail );
    void SetEditedDetail( int index, int detail );
    void EndEditing();

    // Dragging
    void SetHighlightOffset( const g3dVector &offset );
    void ClearHighlightOffset();
    void SetCopyMode( bool val );

    // Other
    /*todo
    annKAnnotationContainerMdbShortcut GetMdbAnnotationContainerShortcut() const;
    uddAnnotationContainerOdbShortcut GetOdbAnnotationContainerShortcut() const;
    annKAnnotationRefContainerShortcut GetContainerShortcut() const;
    sesKViewExtensionShortcut GetViewportShortcut() const;
    */
    QString GetDatabasePath( omuObjectToDisplayTypeEnm type ) const;
    QString GetDatabaseSaveCmd( omuObjectToDisplayTypeEnm type ) const;
    QString GetDefaultDatabaseName( omuObjectToDisplayTypeEnm type ) const;
    cowListString GenerateNewObjectNamesInMdb( int n, const QString &prefix ) const;
    cowListString GenerateNewObjectNamesInOdb( int n, const QString &prefix ) const;

    // Utilities

    // Compute the anchor location in the viewport.
    static g3dPoint GetAnchorLocation( 
        const annCAnchor &a,
        double w, double h,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer );

    // This function can only be used for querying the anchor location
    // in the associated viewport on screen. Not applicable for printing!
    g3dPoint GetAnchorLocation( 
        const annCAnchor &a
        ) const;

    void DrawTextAnnotation(
        int action,
        const annCText &ann,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer 
    ) const;

    void DrawArrow( 
        int action,
        const annCArrow &ann,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer,
        int detail ) const;

private:

    void HighlightAnnotations( gdrRenderer &renderer ) const;

    bool UseAnnotations() const;
    int  HighlightLevel( const annKAnnotationRef & ) const;

    void SelectAnnotations( bool tf, gdrASelector& ) const;
    void PreviewSelections( gdrRenderer & ) const;
    void HighlightEditedAnnotation( gdrRenderer & ) const;

    void DrawAnnotation( 
        int action,
        const annCAnnotation &ann,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer,
        int detail = 0 ) const;

    void SelectAnnotation( 
        bool tf,
        const annKAnnotationRef &ref,
        const annCAnnotation &ann,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrASelector &selector,
        bool singleSelection ) const;

    void SelectText(
        bool tf,
        const annKAnnotationRef &ref,
        const annCText &ann,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrASelector &selector,
        bool singleSelection ) const;

    void SelectArrow( 
        bool tf,
        const annKAnnotationRef &ref,
        const annCArrow &ann,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrASelector &selector,
        bool singleSelection ) const;

    void PreviewAnnotation( 
        const annCAnnotation &ann,
        int detail,
        const g3dVector &offset,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer,
        bool singleSelection = false ) const;

    void PreviewText(
        const annCText &ann,
        const g3dVector &offset,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer ) const;

    void PreviewArrow( 
        const annCArrow &ann,
        int detail,
        const g3dVector &offset,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer,
        bool singleSelection ) const;

    g3dColor GetColor( const QString &colorName ) const;

    static g3dPoint GetNamedAnchorLocation(
        const annCNamedAnchor &a,
        double w, double h );

    static g3dPoint GetViewportAnchorLocation( 
        const annCViewportAnchor &a,
        double w, double h );

    static g3dPoint GetPoint3DAnchorLocation( 
        const annCPoint3DAnchor &a,
        const g3dCamera &camera,
        const g3dXForm &xform,
        gdrRenderer &renderer
        );

    static g3dPoint GetPoint3DAnchorLocation( 
        const annCPoint3DAnchor &a,
        double w, double h,
        const g3dCamera &camera,
        const g3dXForm &xform
        );


    omuAtom m_type; // 40

    // display options data
    sesCDisplayOptions m_localDisplayOptions; // 48

    annKListAnnotationHitRecord m_selections; // 880
    gruHitList *m_hitList; // 912, 114
    int *m_selectedHitCount; // 920, 115

    annKListAnnotationRef m_highlights[sesCMAX_HIGHLIGHT_LEVEL]; // 928

    // annKAnnotationRef -> levels as a bit string
    annKMapAnnotationRef2Int m_levels; // 1248, 156

    g3dVector m_highlightOffset; // 1264, 316
    bool m_offsetActive; // 1276
    bool m_copyMode;  // 1277 if true, highlighted annotations are also painted

    enum {
        MAX_EDITED = 2  // no need for more for now
    };

    int m_numEdited; // 1280, 320
    const annCAnnotation *m_editedAnnotation[MAX_EDITED]; // 1288, 161; 1296, 162
    int m_editedDetail[MAX_EDITED]; // 1304, 326; 1308, 327 

    annKListAnnotationCOW m_temporaryAnnotations; // 1312, 328
};

#endif
