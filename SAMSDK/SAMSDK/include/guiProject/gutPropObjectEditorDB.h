/* -*- mode: c++ -*- */
#ifndef gutPropObjectEditorDB_h
#define gutPropObjectEditorDB_h

// Begin local includes
#include <SVAGMODGAPI.h>
#include <modGQCDialog.h>
#include <rgnCSpaceDimBits.h>

// Forward declarations
class gutPropObjectEditorForm;
class gcmActionItem;
class SAMProcedureForm;
class QLabel;

// Class definition
class SVAGMODGAPI gutPropObjectEditorDB : public modGQCDialog
{
    Q_OBJECT

public:
    virtual int cancelBtnPressed();
    virtual int okBtnPressed();
    virtual void SetCreateMode(bool);

public:
    // Destructor:
    ~gutPropObjectEditorDB();

protected:
    // Constructor:
    gutPropObjectEditorDB(SAMProcedureForm* form, const QString& name,
        uint opts = DIALOG_NORMAL | DIALOG_ACTIONS_SEPARATOR
        | DIALOG_UNPOST_DESTROY, uint actnBtns = OK | CANCEL);
    // Note: opts can be specified to allow changing resize and separator,
    //       but you should never omit the NORMAL and UNPOST_DESTROY flags

private:
    // Copy constructor and assignment operator with no definitions:
    gutPropObjectEditorDB(const gutPropObjectEditorDB&);
    gutPropObjectEditorDB& operator=(const gutPropObjectEditorDB&);

public:
    virtual void Populate() = 0;

    // Interface for setting up the object information and the query proxy:
    virtual void SetDefaultState(
        const QString&,		// object name
        const QString&,		// step name
        const QString&		// region name
    ) = 0;
    virtual void RetrieveEO(
        const QString&,		// object name
        const QString&		// step name
    ) = 0;

    // Interface for setting the information of the region to which the object
    // is applied:
    // Note - The region space information set by SetRegionSpace() is valid for
    //        the Create mode only.

    virtual void SetRegionName(const QString&);

    virtual void SetRegionSpace(rgnCSpaceBits rs) { regionSpace = rs; }
    virtual void SetRegionDim(rgnCDimBits rd) { regionDim = rd; }
    virtual void SetRegionParentDim(rgnCDimBits rd) { regionParentDim = rd; }
    virtual void SetRegionEditedFlag(bool);

    // Interface for setting the information of the coordinate system (CSYS) in
    // which the object is applied:
    virtual void SetCsysName(const QString& /*CSYS ID (0 = Global)*/) = 0;
    void SetCsysEditedFlag(bool/* T = CSYS has been modified */);

    virtual void SetDatumNeeded(bool needed) { datumNeeded = needed; }
    void SetDatumEdited(bool edited) { datumEdited = edited; }
    virtual void SetDatumName(int) = 0;

    // Interface for getting/setting the model information:
    // Note - Currently (4/13/99) the twist DOF information is available via
    //        the assembly only.  Therefore, when this flag is True, it simply
    //        means that at least a part of the model has the twist DOF.

    void SetTwistDofFlag(bool);

    // Interface for getting/setting the "populate" flag, based on which the
    // Populate() method will determine if it should populate the dialog box:
    // Note - These methods are a work-around to the mode infrastructure
    //	      problem in which PopUp() of dialog boxes is always called with
    //	      its argument set to true (= to re-populate dialog), even if the
    //	      PopUp() call is a result of BackUp in the procedre mode.

    bool GetPopulateFlag() const;
    void SetPopulateFlag(bool);

    // Interface for checking data status of the dialog box:
    virtual bool AreDataChanged() const = 0;

    bool bailout() { return !AreDataChanged(); }

    // Interface for obtaining the Creat-vs-Edit mode of the dialog box:
    virtual bool InCreateMode() const = 0;

    // Method for generating a command based on the data currently shown in the
    // dialog box:
    virtual QString CommandString() const = 0;

protected:
    // Methods for setting the object information shown in the dialog box:
    void SetObjectName(const QString&);
    void SetStepName(const QString&);
    void SetTypeName(const QString&);

    // Methods for checking data status of the dialog box:
    virtual bool AreDataComplete() const = 0;
    virtual bool CheckValid() = 0;
    virtual bool IsEditable() const = 0;
    virtual int AnalysisProduct() const; // real return is enum in kprC_typeUtils

    virtual bool PostMissingMessage() const { return false; };

    // Method for getting the common portion of a command string (to be called
    // by the CommandString() method defined by the derived classes):
    QString CommandPrefix() const;

    // Methods for access to information of the current object:
    const QString& ObjectName() const;
    const QString& TypeName() const;

    const QString& StepName() const;
    int	       ProcedureType() const;

    const QString& RegionName() const;
    rgnCSpaceBits RegionSpace() const { return regionSpace; };
    rgnCDimBits RegionDim() const { return regionDim; };
    rgnCDimBits RegionParentDim() const { return regionParentDim; };
    bool TwistDof() const;

    // Members:
    SAMProcedureForm* formMode;	// 424, 53 associated form mode
    bool regionEdited; // 432 T/F = region is/is not edited
    bool csysEdited; // 433 T/F = CSYS is/is not modified
    bool datumEdited; // 434
    bool datumNeeded; // 435 BoltLoad Datum Axis is changed/necessary
    bool processingOK; // 436

    // Members for widgets (to be defined by the derived classes):
    QLabel* nameDataLabel; // 440, 55 Label for object name
    QLabel* typeDataLabel; // 448, 56 Label for object type name
    QLabel* stepDataLabel; // 456, 57 Label for step/procedure name
    QLabel* regionDataLabel; // 464, 58 Label for region name

private:
    // Static methods for GUI action callbacks:
    //   gcmAction *	  -- action object pointer
    //   gcmActionItem * -- action button object pointer
    //   void *		  -- dialog box object pointer
    //   XtPointer	  -- widget callback data
    // Members:
    QString objectName;      // 472, 59; 480, 60 object name
    QString typeName;        // 488, 61; 496, 62 object type name
    QString stepName;        // 504, 63; 512, 64 step name
    QString regionName;      // 520, 65, 528, 66 region name ("" = picked)

    int procedureType;   // 536, 134 procedure type (0 or proc type enum)
    rgnCSpaceBits regionSpace; // 540, 135 region space
    rgnCDimBits regionDim; // 544, 136
    rgnCDimBits regionParentDim; // 548, 137
    bool twistDof;        // 552 flag for model having the twist DOF
    bool populateDialog;  // 553 flag for populating the dialog box
};


//<
// Inline methods
//
inline bool gutPropObjectEditorDB::GetPopulateFlag() const
{
    return (populateDialog);
}

inline const QString& gutPropObjectEditorDB::ObjectName() const
{
    return (objectName);
}

inline int gutPropObjectEditorDB::ProcedureType() const
{
    return (procedureType);
}

inline const QString& gutPropObjectEditorDB::RegionName() const
{
    return (regionName);
}

inline void gutPropObjectEditorDB::SetCsysEditedFlag(bool edited)
{
    csysEdited = edited;
}

inline void gutPropObjectEditorDB::SetPopulateFlag(bool flag)
{
    populateDialog = flag;
}

inline void gutPropObjectEditorDB::SetRegionEditedFlag(bool edited)
{
    regionEdited = edited;
}

inline void gutPropObjectEditorDB::SetTwistDofFlag(bool twist)
{
    twistDof = twist;
}

inline const QString& gutPropObjectEditorDB::StepName() const
{
    return (stepName);
}

inline bool gutPropObjectEditorDB::TwistDof() const
{
    return (twistDof);
}

inline const QString& gutPropObjectEditorDB::TypeName() const
{
    return (typeName);
}

#endif  // #ifdef gutPropObjectEditorDB_h