#ifndef ddbPredefinedFieldStep_h
#define ddbPredefinedFieldStep_h

// Begin local includes
#include <resPredefinedFieldStepSC.h>
#include <utfResEnum.h>

// Forward declarations
class ddbPartInstance;
class ddbAssembly;
class ddbSet;
class ddbElementClass;
class ddbSDLoadDescription;
class ddbSDLoadDescriptionContainer;

class ddbPredefinedFieldStep
{
public:
     ddbPredefinedFieldStep(const resPredefinedFieldStepShortcut& shortcut);

     int numLoads() const;
     int numBCs() const;

     ddbSDLoadDescription DistributedLoad(int key,
					 const ddbElementClass& elemClass,
					 const ddbPartInstance& partInstance,
					 const ddbSet& set,
					 resLoadDescriptorEnm loadDesc,
					 int faceId,
					 bool surfaceBased = false);

     ddbSDLoadDescription DistributedLoad(int key,
					   const ddbElementClass& elemClass,
					   const ddbAssembly& assembly,
					   const ddbSet& set,
					   resLoadDescriptorEnm loadDesc,
					   int faceId,
					   bool surfaceBased = false);

     ddbSDLoadDescription ConcentratedLoad(int key,
					    const ddbPartInstance& partInstance,
					    const ddbSet& set,
					    int dof);

     ddbSDLoadDescription ConcentratedLoad(int key,
					    const ddbAssembly& assembly,
					    const ddbSet& set,
					    int dof);

     ddbSDLoadDescription BC(int key,
			      const ddbPartInstance& partInstance,
			      const ddbSet& set,
			      int dof,
			      resLoadBCTypeEnm type);

     ddbSDLoadDescription BC(int key,
			      const ddbAssembly& assembly,
			      const ddbSet& set,
			      int dof,
			      resLoadBCTypeEnm type);

     ddbSDLoadDescription load(int key) const;

     ddbSDLoadDescription bc(int key) const;

     ddbSDLoadDescriptionContainer load() const;
     ddbSDLoadDescriptionContainer bc() const;

     ddbSDLoadDescription distributedLoad(const ddbPartInstance& partInstance,
					   const ddbSet& set,
					   const ddbElementClass& elemClass,
					   resLoadDescriptorEnm loadDesc,
					   int faceId) const;

     ddbSDLoadDescription distributedLoad(const ddbAssembly& assembly,
					   const ddbSet& set,
					   const ddbElementClass& elemClass,
					   resLoadDescriptorEnm loadDesc,
					   int faceId) const;

     ddbSDLoadDescription concentratedLoad(const ddbPartInstance& partInstance,
					    const ddbSet& set,
					    int dof) const;
    
     ddbSDLoadDescription concentratedLoad(const ddbAssembly& assembly,
					    const ddbSet& set,
					    int dof) const;

     ddbSDLoadDescription bc(const ddbPartInstance& partInstance,
			      const ddbSet& set,
			      resLoadBCTypeEnm type,
			      int dof) const;

     ddbSDLoadDescription bc(const ddbAssembly& assembly,
			      const ddbSet& set,
			      resLoadBCTypeEnm type,
			      int dof) const;

     resPredefinedFieldStepShortcut Shortcut() const { return shortcut; }

private:
     resPredefinedFieldStepShortcut shortcut;
};

#endif // ddbPredefinedFieldStep_h
