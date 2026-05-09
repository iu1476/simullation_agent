#ifndef resFieldStep_h
#define resFieldStep_h

// Begin local includes
#include <clsIntCOW.h>
#include <cowCOW.h>
#include <utfResEnum.h>
#include <odiKElementClassShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKAssemblyShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <resFieldDescriptionContainer.h>
#include <cowMapString2Int.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
template <class T> class ddrShortcut;
typedef ddrShortcut<resFieldDescription> resFieldDescriptionShortcut;

class resFieldStep
{
public:
	resFieldStep();
	resFieldStep(const resFieldStep& fieldStep);

	int NumberField() const { return numField; }

	resFieldDescription& Field(int key,
		resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKBaseInstanceShortcut part,
		const rgnCSetDataShortcut set,
		const QString& varLabel,
		const QString& varDescription,
		const cowListString& componentLabels,
		const resComponentMap& componentMap,
		const resFieldDescriptionShortcut orient,
		resInvariant invariant,
		int numInvariants,
		int partDim);

	resFieldDescription& Field(int key,
		resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKAssemblyShortcut assembly,
		const rgnCSetDataShortcut set,
		const QString& varLabel,
		const QString& varDescription,
		const cowListString& componentLabels,
		const resComponentMap& componentMap,
		const resFieldDescriptionShortcut orient,
		resInvariant invariant,
		int numInvariants,
		int partDim);


	resFieldDescription& field(int key);
	resFieldDescriptionContainer& field() { return fieldMap; }

	const resFieldDescription& constField(int key) const;
	const resFieldDescriptionContainer& constField() const { return fieldMap; }

	void  GenerateFieldIndexMap();
	void  GenerateDataTypeMap();

	// Returns key if found; -1 if not found.
	int fieldKey(resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKBaseInstanceShortcut part,
		const rgnCSetDataShortcut set,
		const QString& varLabel) const;

	int fieldKey(resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKAssemblyShortcut part,
		const rgnCSetDataShortcut set,
		const QString& varLabel) const;

	// Returns dataType if found; resNUM_DATA_TYPE if not found.
	resDataTypeEnm findDataType(const odiKElementClassShortcut elemClass,
		const odiKBaseInstanceShortcut part,
		const QString& varLabel) const;

	resDataTypeEnm findDataType(const odiKElementClassShortcut elemClass,
		const odiKAssemblyShortcut part,
		const QString& varLabel) const;

	resFieldDescription& field(resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKBaseInstanceShortcut part,
		const rgnCSetDataShortcut set,
		const QString& varLabel);

	resFieldDescription& field(resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKAssemblyShortcut assem,
		const rgnCSetDataShortcut set,
		const QString& varLabel);

	const resFieldDescription& constField(resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKBaseInstanceShortcut part,
		const rgnCSetDataShortcut set,
		const QString& varLabel) const;

	const resFieldDescription& constField(resDataTypeEnm type,
		resOutputPositionEnm position,
		int locationIndex,
		const odiKElementClassShortcut elemClass,
		const odiKAssemblyShortcut part,
		const rgnCSetDataShortcut set,
		const QString& varLabel) const;

	bool LookupField(int key) const;

	// Database interface
	virtual resFieldStep* Copy() const;
	static resFieldStep* Ctor(resFieldStep*);
	static void Dtor(resFieldStep*);

	// For dynamic casting only
	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

public: // Database interface
	resFieldStep(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	static void Dtor(clsIntCOW* cow);
	static void InitializeMetadata(clsClassRegistrar& reg);
	virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
	int numField; // 8, 2
	resFieldDescriptionContainer fieldMap; // 16

	// This is a map of string keys to indices. The key is built as:
	//  dataType:outputPos:locIndex:varLabel:asmPath:partInstPath:setPath:elemClassIndex
	cowMapString2Int  fieldIndexMap; // 96

	// This is a map of string keys to dataType. The key is built as:
	//  varLabel:asmPath:partInstPath:elemClassIndex
	cowMapString2Int dataTypeMap; // 120

	clsUid m_ClsUid;
};

COWCOW2_DECL(resFieldStep, cowVirtual);

#endif