/* -*- mode: c++ -*- */
#ifndef oslGSelectionToolsetGui_h
#define oslGSelectionToolsetGui_h


// Begin Local Includes
#include <SQTGAPI.h>
#include <SAMToolsetGui.h>
#include <omiSingleton.h>

#include <g3dTypes.h>
#include <oslGFilterContext.h>
#include <sesCPickGC.h>


// Forward Declarations

class QToolButton;
class QComboBox;
class SAMComboBox;
class oslGOptionsProxy;
class oslGSelectionOptionsDB;
class SAMToolBar;
// Enums

/// Flags for filter types.
enum oslGFilterType
{
    oslG_FILTER_NONE = 0,         ///< None.
    oslG_FILTER_ALL = 1 << 0,    ///< All of the basic entities.
    oslG_FILTER_CELL = 1 << 1,    ///< Cells.
    oslG_FILTER_FACE = 1 << 2,    ///< Faces.
    oslG_FILTER_EDGE = 1 << 3,    ///< Edges.
    oslG_FILTER_VERTEX = 1 << 4,    ///< Vertices.
    oslG_FILTER_ELEMENT = 1 << 5,    ///< Elements.
    oslG_FILTER_NODE = 1 << 6,    ///< Nodes.
    oslG_FILTER_DATUM = 1 << 7,    ///< Datums.
    oslG_FILTER_REF_POINT = 1 << 8,    ///< Reference points.
    oslG_FILTER_PART_INSTANCE = 1 << 9,    ///< Part instances.
    oslG_FILTER_FEATURE = 1 << 10,   ///< Features.
    oslG_FILTER_ASSEMBLY_WIRE = 1 << 11    ///< Assembly wires.  (NYI)
};


// Class definition

class SQTGAPI oslGSelectionToolsetGui
    :   public SAMToolsetGui,
        public omiSingleton<oslGSelectionToolsetGui>
{
    friend class omiSingleton<oslGSelectionToolsetGui>;

    Q_OBJECT

public:

    typedef void (*OptionsChangedCB)(const oslGFilterContext&, void*);

    /// Destructor.
    ~oslGSelectionToolsetGui();

    /// Returns a instance.
    static oslGSelectionToolsetGui* getoslGSelectionToolsetGui();

    /// Truns on or off the object-action selection mode in Selection toolbar.
    void setOASelectionMode(
        bool state                  ///< true to enable the object-action selection.
    );

    /// Returns true if the object-action selection mode in Selection toolbar
    /// is turned on.
    bool isOASelectionMode() const { return m_oaSelectionMode; }

    /// Sets the types to be included by the selection filter for object-action
    /// selection.
    void setFilterTypes(
        int types,                  ///< Filter types to be included.
        oslGFilterType defaultType = oslG_FILTER_NONE  ///< Default filter type.
    );

    /// Sets the current filter type for object-action selection.
    bool setCurrentFilterType(
        oslGFilterType type        ///< Current filter type.
    );

    /// Returns the current filter type for object-action selection.
    oslGFilterType getCurrentFilterType() const;

    /// Sets the state of the Select button.
    void setSelectButtonState(
        bool state,                 ///< true to set the button state to on.
        bool action                 ///< true to invoke associated actions besides GUI state change.
    );

    /// Returns true if the state of the Select button is on.
    bool getSelectButtonState() const { return m_selectBtnState; }

    /// Sets the state of the Pick-Closest button.
    void setPickClosestButtonState(
        bool state,                 ///< true to set the button state to on.
        bool action                 ///< true to invoke associated actions besides GUI state change.
    );

    /// Returns true if the state of the Pick-Closest button is on.
    bool getPickClosestButtonState() const
    {
        return m_currentFC.pickClosest;
    }

    /// Sets the state of the Preselect button.
    void setPreselectButtonState(
        bool state,                 ///< true to set the button state to on.
        bool action                 ///< true to invoke associated actions besides GUI state change.
    );

    /// Returns true if the state of the Preselect button is on.
    bool getPreselectButtonState() const
    {
        return m_currentFC.pickPreselect;
    }

    /// Sets the mode of the Pick-Thru flyout button.
    void setPickThruButtonMode(
        sesCPickThruEnum pickThru, ///< Pick-thru behavior.
        bool action                 ///< true to invoke associated actions besides GUI state change.
    );

    /// Returns the mode of the Pick-Thru flyout button.
    sesCPickThruEnum getPickThruButtonMode() const
    {
        return m_currentFC.pickThru;
    }

    /// Sets the mode of the Drag-Shape flyout button.
    void setDragShapeButtonMode(
        sesCPickApertureTypeEnum shape,///< Drag-select shape.
        bool action                     ///< true to invoke associated actions besides GUI state change.
    );

    /// Returns the mode of the Drag-Shape flyout button.
    sesCPickApertureTypeEnum getDragShapeButtonMode() const
    {
        return m_currentFC.pickShape;
    }

    /// Sets the mode of the Drag-Criteria flyout button.
    void setDragCriteriaButtonMode(
        g3dHitCriteriaEnum criteria,   ///< Criteria for drag-select.
        bool action                     ///< true to invoke associated actions besides GUI state change.
    );

    /// Returns the mode of the Drag-Criteria flyout button.
    g3dHitCriteriaEnum getDragCriteriaButtonMode() const
    {
        return m_currentFC.pickCrossing;
    }

    // Returns the current selection context.
    // NOTE: API related to Selection Options dialog box; to be reviewed.
    const oslGFilterContext& getCurrentSelectionOptions() const
    {
        return m_currentFC;
    }

    // Performs necessary actions when a pick step becomes active and modifies
    // the given selection context as needed.  This API is to be called by
    // mode infrastructure code.
    void onEnterPickStep(
        oslGFilterContext& context     // Selection context.
    );

    // Performs necessary actions when the current pick step is no longer
    // active.  This API is to be called by mode infrastructure code.
    void onExitPickStep();

    // Sets the callback to be invoked upon changes in selection options for
    // procedure selection.
    void setProcOptionsChangedCallback(
        OptionsChangedCB callback,      // Callback function.
        void* clientData                // Callback data.
    );

    // Removes the callback to be invoked upon changes in selection options for
    // procedure selection.
    void removeProcOptionsChangedCallback();

    // NOTE: API for Selection Options dialog box; to be removed.
    void onSelectionOptionsChanged(const oslGFilterContext& context);

    // NOTE: temporary hack; to be removed when the code in filter method impl
    //       is redesigned; also to be removed from .xml
    oslGSelectionOptionsDB* zGgetOptionsDialog();
    void zInitializeOptionsDialogState(oslGFilterContext& context);

    // Returns true if the toolset has been created.
    static bool isCreated() { return m_created; }

private slots:
    void onCmdPickAllEntitiesAction();
    void onCmdPickIntEntitiesAction();
    void onCmdPickExtEntitiesAction();
    /*todo
    // Message handlers.
    int onCmdOAFilterCombo(FXObject*, FXSelector, void*);
    int onCmdProcFilterCombo(FXObject*, FXSelector, void*);
    int onCmdSelectButton(FXObject*, FXSelector, void*);
    int onCmdPickClosestButton(FXObject*, FXSelector, void*);
    int onCmdPreselectButton(FXObject*, FXSelector, void*);
    int onCmdPickThruButton(FXObject*, FXSelector, void*);
    int onCmdDragShapeButton(FXObject*, FXSelector, void*);
    int onCmdDragCriteriaButton(FXObject*, FXSelector, void*);
    */
protected:

    /// Constructor.
    oslGSelectionToolsetGui();

    // Creates the toolset's tool bar items.
    void createToolbarItems();

    // Sets the current filter type for object-action selection by index.
    void setCurrentOAFilterIndex(
        int index,                  // Filter index.
        bool action                 // true to invoke associated actions besides GUI state change.
    );

    // Updates the given pick context for object-action selection according to
    // the specified filter type.
    void updateOAFilter(
        oslGFilterType type,       // Filter type.
        sesCPickGC& filter         // Pick context.
    );

    // Sets the types to be included by the selection filter for procedure
    // selection.
    void setProcFilterTypes(
        const oslGFilterContext& context // Filter context.
    );

    // Sets the current filter type for procedure selection.
    bool setCurrentProcFilterType(
        unsigned int type           // Current filter type.
    );

    // Returns the current filter type for procedure selection.
    unsigned int getCurrentProcFilterType() const;

    // Sets the current filter type for procedure selection by index.
    void setCurrentProcFilterIndex(
        int index,                  // Filter index.
        bool action                 // true to invoke associated actions besides GUI state change
    );

    // Modifies the given selection context as needed and sets the resulting
    // context for procedure selection.
    void mergeProcFilterContext(
        oslGFilterContext& context // Selection context.
    );

    // Invokes the callback function set for the procedure selection.
    void onProcSelectionOptionsChanged();

    // Updates the GUI state of the toolset.
    void updateGuiState();

    // Updates the GUI state of the individual components of the toolset.
    void updateOAFilterState();
    void updateSelectButtonState();
    void updatePickClosestButtonState();
    void updatePreselectButtonState();
    void updatePickThruFlyoutState();
    void updateDragShapeFlyoutState();
    void updateDragCriteriaFlyoutState();

    // Saves the applicable GUI state to user preferences.
    void saveUserPreferences();

private:

    // Creates the filter data for object-action selection.
    void createOASelectionFilterData();

    // Creates the filter data for procedure selection.
    void createProcSelectionFilterData();

    // Creates the mappings between filter types for object-action selection
    // and those for procedure selection.
    void createSelectionFilterMappings();

    // Sets the size of the filter combo box.
    void setFilterComboSize();

    // Returns the equivalent procedure-selection filter type for the given
    // object-action-selection filter type.
    unsigned int getEquivalentProcFilter(
        oslGFilterType                 // Filter for object-action selection.
    ) const;

    // Returns the equivalent object-action-selection filter type for the given
    // procedure-selection filter type.
    oslGFilterType getEquivalentOAFilter(
        unsigned int                    // Filter for procedure selection.
    ) const;

    // Changes the current selection context as needed at the end of a pick
    // step.
    void adjustCurrentFilterContext();

    // Data members.
    static bool m_created;

    bool m_oaSelectionMode; // 273
    bool m_selectBtnState; // 274
    bool m_inPickStep; // 275

    sesCPickGC m_oaFilterGC; // 280
    oslGFilterContext m_currentFC; // 896, 224
    oslGFilterContext m_prefFC; // 928, 232
    oslGFilterType m_equiOAFilter; // 960, 240
    unsigned int m_equiProcFilter; // 964, 241
    OptionsChangedCB m_procOptionsChangedCB; // 968, 121
    void* m_procOptionsChangedCBData; // 976, 122 

	SAMComboBox* elemSelectTypeComboBox;
    /*todo
    FXSwitcher* m_filterSwitcher;
    AFXComboBox* m_oaFilterCombo;
    AFXComboBox* m_procFilterCombo;

    AFXToolButton* m_selectBtn;
    AFXToolButton* m_closestEntityBtn;
    AFXToolButton* m_preselectBtn;
    */

    QToolButton* m_intExtEntitiesFBtn; // 1032, 129
    /*todo
    AFXFlyoutButton* m_intExtEntitiesFBtn; // 1032, 129
    AFXFlyoutButton* m_dragShapeFBtn; // 1040, 130
    AFXFlyoutButton* m_dragCriteriaFBtn; // 1048, 131
    FXPopup* m_intExtEntitiesPopup; // 1056, 132
    
    FXPopup* m_dragCriteriaPopup; // 1072, 134
    */

    QComboBox* m_dragShapePopup;
    /*
    FXPopup* m_dragShapePopup; // 1064, 133
    */

    // Data member for Selection Options dialog box; to be reviewed.
    oslGSelectionOptionsDB* m_optionsDB;

private:
    void setPickThruStatus(sesCPickThruEnum pickThru);

public Q_SLOTS:
    void onCmdChangeElemSelectType(int);
    void onCmdChangeDragType(int);
};

#endif  // #ifdef oslGSelectionToolsetGui_h