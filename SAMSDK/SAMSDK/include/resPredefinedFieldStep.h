#ifndef resPredefinedFieldStep_h
#define resPredefinedFieldStep_h

// Begin local includes
#include <clsIntCOW.h>
#include <utfResEnum.h>
#include <odiKElementClassShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <odiKAssemblyShortcut.h>
#include <cowCOW.h>
#include <resLoadBCDescContainer.h>
#include <resLoadBCDescShortcut.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations

class resPredefinedFieldStep
{
public:
     resPredefinedFieldStep();
     resPredefinedFieldStep(const resPredefinedFieldStep& fieldStep);

     int GetNumLoads() const { return numLoad; }
     int GetNumBCs() const { return numBC; }

     void CreateDistributedLoad(int key,
				const odiKElementClassShortcut& elemClass,
				const odiKBaseInstanceShortcut& part,
				const rgnCSetDataShortcut& set,
				resLoadDescriptorEnm loadDesc,
				int faceId,
				bool surfaceBased = false);

     void CreateDistributedLoad(int key,
				const odiKElementClassShortcut& elemClass,
				const odiKAssemblyShortcut& assembly,
				const rgnCSetDataShortcut& set,
				resLoadDescriptorEnm loadDesc,
				int faceId,
				bool surfaceBased = false);

     void CreateConcentratedLoad(int key,
				 const odiKBaseInstanceShortcut& pI,
				 const rgnCSetDataShortcut& set,
				 int dof);

     void CreateConcentratedLoad(int key,
				 const odiKAssemblyShortcut& assembly,
				 const rgnCSetDataShortcut& set,
				 int dof);

     void CreateBC(int key,
		   const odiKBaseInstanceShortcut& part,
		   const rgnCSetDataShortcut& set,
		   int dof,
		   resLoadBCTypeEnm type);

     void CreateBC(int key,
		   const odiKAssemblyShortcut& assembly,
		   const rgnCSetDataShortcut& set,
		   int dof,
		   resLoadBCTypeEnm type);

     resLoadBCDescription& GetLoad(int key);

     const resLoadBCDescription& ConstGetLoad(int key) const;

     resLoadBCDescription& GetBC(int key);

     const resLoadBCDescription& ConstGetBC(int key) const;

     resLoadBCDescription& GetDistributedLoad(const odiKBaseInstanceShortcut& part,
					       const rgnCSetDataShortcut& set,
					       const odiKElementClassShortcut& elemClass,
					       resLoadDescriptorEnm loadDesc,
					       int faceId);

     resLoadBCDescription& GetDistributedLoad(const odiKAssemblyShortcut& assembly,
					       const rgnCSetDataShortcut& set,
					       const odiKElementClassShortcut& elemClass,
					       resLoadDescriptorEnm loadDesc,
					       int faceId);

     const resLoadBCDescription& ConstGetDistributedLoad(const odiKBaseInstanceShortcut& part,
							  const rgnCSetDataShortcut& set,
							  const odiKElementClassShortcut& elemClass,
							  resLoadDescriptorEnm loadDesc,
							  int faceId) const;

     const resLoadBCDescription& ConstGetDistributedLoad(const odiKAssemblyShortcut& assembly,
							  const rgnCSetDataShortcut& set,
							  const odiKElementClassShortcut& elemClass,
							  resLoadDescriptorEnm loadDesc,
							  int faceId) const;

     resLoadBCDescription& GetConcentratedLoad(const odiKBaseInstanceShortcut& part,
						const rgnCSetDataShortcut& set,
						int dof);

     resLoadBCDescription& GetConcentratedLoad(const odiKAssemblyShortcut& assembly,
						const rgnCSetDataShortcut& set,
						int dof);

     const resLoadBCDescription& ConstGetConcentratedLoad(const odiKBaseInstanceShortcut& part,
							   const rgnCSetDataShortcut& set,
							   int dof) const;

     const resLoadBCDescription& ConstGetConcentratedLoad(const odiKAssemblyShortcut& assembly,
							   const rgnCSetDataShortcut& set,
							   int dof) const;

     resLoadBCDescription& GetBC(const odiKBaseInstanceShortcut& part,
				  const rgnCSetDataShortcut& set,
				  resLoadBCTypeEnm type,
				  int dof);

     resLoadBCDescription& GetBC(const odiKAssemblyShortcut& assembly,
				  const rgnCSetDataShortcut& set,
				  resLoadBCTypeEnm type,
				  int dof);

     const resLoadBCDescription& ConstGetBC(const odiKBaseInstanceShortcut& part,
					     const rgnCSetDataShortcut& set,
					     resLoadBCTypeEnm type,
					     int dof) const;

     const resLoadBCDescription& ConstGetBC(const odiKAssemblyShortcut& assembly,
					     const rgnCSetDataShortcut& set,
					     resLoadBCTypeEnm type,
					     int dof) const;

     resLoadBCDescriptionContainer& GetLoad() { return loadMap; }
     const resLoadBCDescriptionContainer& ConstGetLoad() const { return loadMap; }

     resLoadBCDescriptionContainer& GetBC() { return bcMap; }
     const resLoadBCDescriptionContainer& ConstGetBC() const { return bcMap; }

     virtual resPredefinedFieldStep* Copy() const;

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

public: // Database interface
    resPredefinedFieldStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
     int numLoad; // 8, 2
     int numBC; // 12, 3
     resLoadBCDescriptionContainer loadMap; // 16
     resLoadBCDescriptionContainer bcMap; // 96

     clsUid m_ClsUid; // 176
};

COWCOW2_DECL(resPredefinedFieldStep, cowVirtual);

#endif
