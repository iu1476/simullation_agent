
#ifndef rgnKElementToSurfStep_h
#define rgnKElementToSurfStep_h


#include <cowListString.h>
#include <gdyCompositeHitSet.h>
#include <modCDialogStep.h>
#include <omuVarrayPtr.h>
#include <rgnCRegionType.h>
#include <rgnKTypes.h>


class ftrFeatureList;
class gdyEditor;
class gcuScene;
class modCMethod;
class rgnKRegion;


class rgnKElementToSurfStep : public modCDialogStep
{
public:
   
    rgnKElementToSurfStep(
        int seqNum,
        rgnCRegionTypeEnum regionType,
        gcuScene* scene,
        bool allowed_on_linked_part = false,
        bool single_select = false
    );

 
    virtual ~rgnKElementToSurfStep();
    virtual void Execute(const modCMethodFactory* methodFactory, modCStepReceiver* stepReceiver);
    virtual void Cancel();
    
    rgnKRegion GetSelectedRegion() const;
    void SetDefaultGuiData(const cowListString& names = cowListString());

private:
   
    void CollectRegions();

    void SortByNames(const cowListString& eligNames,
        const cowListString& eligTypes,
        cowListString& sortedNames,
        cowListString& sortedTypes);

	cowListInt GetIds(const ftrFeatureList&) const;

private:
    gcuScene* m_scene; 
    rgnCRegionTypeEnum m_eRegionType; 

    const ftrFeatureList* m_flist; 

    cowListString m_eligibleSetNames; 
    cowListString m_eligibleSetTypes; 

 
    bool m_allowNativeMesh; 
    bool m_qPickOne; 
    bool cancelCalled; 

    bool m_SingleSelect;

}; 

#endif  