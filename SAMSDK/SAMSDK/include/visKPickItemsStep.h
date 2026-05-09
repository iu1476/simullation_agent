/* -*- mode: c++ -*- */

#ifndef visKPickItemsStep_h
#define visKPickItemsStep_h

// Begin local includes
#include <gdyCompositePickStep.h>
#include <gslPoint.h>
#include <sesCPickGC.h>
#include <dgbCEnums.h>

#include <omiBtree.h>

// Forward Declarations
class visKMeshEditor;
class gdySingleCompHit;
class modCComboMethod;
class modCMethodFactory;
class odiKModel;

// signature of static method used for populating the combo box
typedef void (*ComboBoxPopulateCB) (void*, cowListString&, int&, QString&, bool&);
typedef void (*ComboBoxUpdateCB) (void*, int);

// Class declaration
class visKPickItemsStep : public gdyCompositePickStep
{
public:
    visKPickItemsStep(gdyEditor* e,
        int seqNum,
        bool,          // pick one only
        bool,          // pick ids, not coordinates
        bool = true    // cancel mode if readyToConfirm is false
    );  

    // Pick settings for meshes
    void SetPickInstances();
    void SetPickOdbCsys();
    void SetPickUserCsys();

    void SetPickNodes()
    {
        PickGC().SetPickNodes(true); selectType = dgbC_SELECT_NODE_PICK;
    }
    void SetPickElemEdges()
    {
        PickGC().SetPickElemEdges(true); selectType = dgbC_SELECT_EDGES;
    }

    void SetPickElemFaces()
    {
        PickGC().SetPickElemFaces(true); selectType = dgbC_SELECT_FACES;
    }
    void SetPickElements()
    {
        PickGC().SetPickElements(true); selectType = dgbC_SELECT_ELEMENT_PICK;
    }
    void SetPickMesh()
    {
        PickGC().SetPickMesh(true); selectType = dgbC_SELECT_PART_INSTANCES;
    }
    void SetPickMeshSurfaces()
    {
        PickGC().SetPickMeshSurfaces(true); selectType = dgbC_SELECT_FACES;
    }
    void SetPickElementSets()
    {
        PickGC().SetPickElemSets(true); selectType = dgbC_SELECT_ELEMENT_SETS;
    }
    void SetPickNodeSets()
    {
        PickGC().SetPickNodeSets(true); selectType = dgbC_SELECT_NODE_SETS;
    }
    void SetPickMaterials()
    {
        PickGC().SetPickMaterials(true); selectType = dgbC_SELECT_MATERIALS;
    }
    void SetPickSections()
    {
        PickGC().SetPickSections(true); selectType = dgbC_SELECT_SECTIONS;
    }
    void SetPickLayups()
    {
        PickGC().SetPickLayups(true); selectType = dgbC_SELECT_LAYUPS;
    }
    void SetPickPlies()
    {
        PickGC().SetPickPlies(true); selectType = dgbC_SELECT_PLIES;
    }
    void SetPickElTypes()
    {
        PickGC().SetPickElTypes(true); selectType = dgbC_SELECT_ELTYPES;
    }

    // Destructor not redefined.
    virtual ~visKPickItemsStep();
    void SetForQuikPick(int selected); //1 based index to selected item

    void InitializeSetIds(gdyCompHitType);

    virtual void Done(modCMethod*);
    virtual void Cancel();

    virtual void DirectManipulation(
        modCMethodReceiver::DirectManipReason,
        modCMethod*);

    void ActivateKeyinMethod(bool tf);

    void AllowIntegerKeyin(int defVal = 1);
    void GetTypedInteger(int&) const;

    void AllowPointKeyin(double x = 0.0,
        double y = 0.0,
        double z = 0.0);
    void GetTypedPoint(double&, double&, double&) const;
    virtual bool ReadyToConfirm() const;

    void UseComboMethod(void* comboBoxClient, ComboBoxPopulateCB, ComboBoxUpdateCB,
        int comboSize = 8, bool setComboSize = false);
    void ResetComboData(const cowListString& resetVal, int choice);
    void GetComboValAsString(QString&);

    virtual g3dPoint getG3dPoint() const;

    virtual bool getPickData(omuPrimTuple&);
    virtual void getPickedNode(omuPrimTuple&) const;

    dgbCSelectTypeEnm GetSelectType() const { return selectType; }

    // Access to our visKMeshEditor instance
    visKMeshEditor* MeshEditor() const;

    virtual void ApplySettings();

protected:
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void ValueChanged(modCMethod*);

    virtual void Resume();
    virtual void Suspend();

    virtual void ConfirmAction(modCPickMethod*);
    virtual void RepopulateHitlist();

    virtual bool StoreKeyinValue();
    virtual modCScalarMethod* SetKeyinMethod(const modCMethodFactory*);

    void setQuikPickEntity(int entity);
    void quikPickUndo();
    void quikPickRedo();

private:

    void UpdateEditorHitLists();

    void ExpandSetPick(const gdyCompositeHitSet* pick,
        gdyCompHitType pickType,
        gdyCompositeHitSet& expanded_picks,
        bool dragging);

    void ExpandSetPickForHit(const odiKModel& model,
        const gdyCompositeHit*& hit,
        gdyCompositeHit*& setPick,
        float depth = 0.0);

    //mesh specific method for ExpandFeatureAngle 
    void ExpandFeaturePick(double angle,
        const gdySingleCompHit& single_pick,
        gdyCompHitType hit_type,
        bool useFeatureEdge, //not supported
        gdyCompositeHitSet& expanded_picks);

    void InputPickToFeatureFaces(double angle,
        bool internal_flag,
        bool external_flag,
        const gdyCompositeHit& comphit,
        bool useFeatureEdge, // not supported
        gdyCompositeHitSet& grand_set,
        gdyCompositeHitSet& expanded_pick);

    void UpdateComboMenu(const modCMethodFactory*);

    gslPoint _typed_point; // 2016, 252
    int _typed_integer; // 2056, 514

    bool useComboMethod; // 2060
    int comboSize; // 2064, 516
    bool setComboSize; // 2068,
    modCComboMethod* comboMethod; // 2072, 259

    void* comboBoxClient; // 2080, 260
    ComboBoxPopulateCB cbpopCB;  // 2088, 261
    ComboBoxUpdateCB cbupdCB;  // 2096, 262
    int* setIds; // 2104, 263
    int* instanceSetIds;  // 2112, 264
    dgbCSelectTypeEnm selectType; // 2120, 530

    bool cancelIfEmpty_; // 2124

    void SetupMB3Installers() const;
};

typedef gdyCompositeHit* gdyCompositeHitP;
OMIBTREE_DECL(float, gdyCompositeHitP, visKBtreeZsortHits);

#endif /* visKPickItemsStep_h */