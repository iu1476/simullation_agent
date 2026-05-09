/* -*- mode: c++ -*- */
#ifndef oslGSelectionOptionsDB_h
#define oslGSelectionOptionsDB_h


// Begin local includes
#include <SAMDialog.h>

#include <oslGFilterContext.h>


// Forward declarations
/*
class AFXComboBox;
class AFXFlyoutButton;
class AFXToolButton;
class FXPopup;
class FXIcon;
*/

class oslGFilterStringData
{
public:
    QString text;
    uint mask;
    oslGFilterStringData(const QString& t, uint m) : text(t), mask(m) {}
    oslGFilterStringData() :mask(0) {}
    oslGFilterStringData& operator = (const  oslGFilterStringData& rhs)
    {
        if (&rhs != this) { text = rhs.text; mask = rhs.mask; } return *this;
    }
};

/* todo
class oslGSelectionOptionsDB : public SAMDialog
{
    Q_OBJECT
public:

    enum
    {
        ID_FIRST = AFXDialog::ID_LAST,

        // Crossing flyout   (g3d_Types.h / g3d_HitCriteriaEnum)
        ID_CROSSING_FIRST,
        ID_CROSSING_LAST = ID_CROSSING_FIRST + 10,

        // Drag shape flyout (sesC_PickGC.h / sesC_PickApertureTypeEnum)
        ID_SHAPE_FIRST,
        ID_SHAPE_LAST = ID_SHAPE_FIRST + 10,

        // InOut flyout      (sesC_PickGC.h / sesC_PickThruEnum)
        ID_THRU_FIRST,
        ID_THRU_LAST = ID_THRU_FIRST + 10,

        ID_FILTER,      // Filter combo
        ID_VISIBLE,     // Pick visible (pick closest) button
        ID_PRESELECT,   // Pick preselection active
        ID_ISOLINES,    // Isolines button

        ID_LAST
    };

    int onCmdPickCrossing(FXObject*, FXSelector, void*);
    int onUpdPickCrossing(FXObject*, FXSelector, void*);
    int onCmdPickShape(FXObject*, FXSelector, void*);
    int onUpdPickShape(FXObject*, FXSelector, void*);
    int onCmdPickThru(FXObject*, FXSelector, void*);
    int onUpdPickThru(FXObject*, FXSelector, void*);
    int onCmdFilter(FXObject*, FXSelector, void*);
    int onUpdFilter(FXObject*, FXSelector, void*);
    int onCmdVisible(FXObject*, FXSelector, void*);
    int onUpdVisible(FXObject*, FXSelector, void*);
    int onCmdPreselect(FXObject*, FXSelector, void*);
    int onUpdPreselect(FXObject*, FXSelector, void*);
    int onCmdIsoLines(FXObject*, FXSelector, void*);
    int onUpdIsoLines(FXObject*, FXSelector, void*);

public:

    /// Constructor.
    oslGSelectionOptionsDB();

    /// Destructor.
    ~oslGSelectionOptionsDB();

    /// Initializes widgets in this dialog. This method will fill the
    /// filter combo box and show or hide buttons as appropriate.
    void initializeToolboxState(
        const oslGFilterContext& context    /// Initialization data.
    );

    virtual void show();
protected:

    /// Sets the crossing picking option and passes it to the filter method.
    void setPickCrossing(g3d_HitCriteriaEnum pc);

    /// Sets the drag selection shape and passes it to the filter method.
    void setPickShape(sesC_PickApertureTypeEnum ps);

    /// Sets the "interior/exterior" picking option and passes it to the filter method.
    void setPickThru(sesC_PickThruEnum pt);

    /// Sets the "pick closest" (pickVisible) option and passes it to the filter method.
    void setVisible(bool pt);

    /// Sets the "pick preselect" (pickPreselect) option and passes it to the filter method.
    void setPreselect(bool pt);

    /// Sets the isoline display option and passes it to the filter method.
    void setIsoLines(bool pt);

    /// Sets the item to be picked and passes it to the filter method.
    void setFilter(FXuint mask);

    /// Sets visible buttons in the dialog. The btns argument is composed
    /// with binary OR from the following bits:
    ///
    ///      sesC_PICK_CLOSEST
    ///      sesC_PICK_PRESELECT
    ///      sesC_PICK_THRU
    ///      sesC_PICK_DRAG
    ///      sesC_PICK_SHAPE
    ///      sesC_PICK_ISO_LINES
    ///
    /// The argument to this function is normally received from the filter
    /// method in the enableFlags field of the filter context.
    ///
    void updateFilterButtons(
        FXuint btns             ///> Combination of buttons to show
    );


    /// Sets items in the filter combo box according to the enabledFilters
    /// in the given filter context.  The filter is a binary OR of the
    /// following bits:
    ///
    ///      sesC_FILTER_MAX_DIM
    ///      sesC_FILTER_VERTS
    ///      sesC_FILTER_EDGES
    ///      sesC_FILTER_FACES
    ///      sesC_FILTER_CELLS
    ///      sesC_FILTER_SKINS
    ///      sesC_FILTER_PNTELMS
    ///      sesC_FILTER_LINES
    ///      sesC_FILTER_SHELLS
    ///      sesC_FILTER_SOLIDS
    ///      sesC_FILTER_MAX_DIM
    ///
    void updateFilterItems(const oslGFilterContext& context);

    void processValueChanged(const oslGFilterContext& context);

private:

    // Member
    oslGFilterStringData* defaultFilterStrings;

    AFXComboBox* filterCombo;

    FXbool contextInitialized;
    oslGFilterContext m_filterContext;

    AFXFlyoutButton* crossingFlyoutBtn;
    AFXFlyoutButton* shapeFlyoutBtn;
    AFXFlyoutButton* intExtFlyoutBtn;
    AFXToolButton* visibleIconBtn;
    AFXToolButton* preselectIconBtn;
    AFXToolButton* isoLinesBtn;

    FXPopup* crossingPopup;
    FXPopup* shapePopup;
    FXPopup* intExtPopup;

};
*/
#endif  // #ifdef oslGSelectionOptionsDB_h