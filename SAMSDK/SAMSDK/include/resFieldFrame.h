#ifndef resFieldFrame_h
#define resFieldFrame_h

//
// Begin local includes
#include <clsIntCOW.h>
//
#include <utfResEnum.h>
#include <resResultEnum.h>
#include <odiKElementClassShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <rgnCSetDataShortcut.h>
#include <resTypes.h>
#include <resFieldContainer.h>

#include <resTreeString1DArrayListInt.h>
#include <cowCOW.h>

#include <clsUid.h>

//
// Forward declarations
//
class bmeFEMFaceList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class A> class resScalar;
typedef resScalar<float> resScalarFlt;
typedef resScalar<double> resScalarDbl;
typedef resScalar<int> resScalarInt;
template <class A> class resTensor;
typedef resTensor<float> resTensorFlt;
typedef resTensor<double> resTensorDbl;
template <class A> class resVector;
typedef resVector<float> resVectorFlt;
typedef resVector<double> resVectorDbl;
template <class A> class resQuaternion;
typedef resQuaternion<float> resQuaternionFlt;
typedef resQuaternion<double> resQuaternionDbl;
template <class A> class resMatrix;
typedef resMatrix<float> resMatrixFlt;
class resEnumeration;
class resScalarBool;
class ddrDdb;
template <class A, class B> class mdlContainer;
typedef mdlContainer<QString, ddrDdb> ddrDdbContainer;

//
//
//

class resFieldFrame
{
public:
	resFieldFrame();

	int GetNumField() const { return fieldMap.Size(); }

	void AllocateField(const resFieldDescription& fieldDesc, resFieldDataFloat& fieldData) const;
	void AllocateField(const resFieldDescription& fieldDesc, resFieldDataDouble& fieldData) const;
	void AllocateField(const resFieldDescription& fieldDesc, resFieldDataFloat& fieldData,
		resFieldDataFloat& quatData) const;
	void AllocateField(const resFieldDescription& fieldDesc, resFieldDataDouble& fieldData,
		resFieldDataDouble& quatData) const;
	void AllocateField(const resFieldDescription& fieldDesc, resFieldDataInt& fieldData) const;
	void AllocateField(const resFieldDescription& fieldDesc, resFieldDataBool& fieldData) const;
	void AllocateField(const resFieldDescription& fieldDesc, resFieldDataEnm& fieldData) const;

	void AddField(const resFieldDescriptionShortcut& fieldDesc, const ddrDdbContainer& ddbCont,
		resFieldDataFloat& fieldData);
	void AddField(const resFieldDescriptionShortcut& fieldDesc, const ddrDdbContainer& ddbCont,
		resFieldDataDouble& fieldData);
	void AddField(const resFieldDescriptionShortcut& fieldDesc, const ddrDdbContainer& ddbCont,
		resFieldDataFloat& fieldData, resFieldDataFloat& quatData);
	void AddField(const resFieldDescriptionShortcut& fieldDesc, const ddrDdbContainer& ddbCont,
		resFieldDataDouble& fieldData, resFieldDataDouble& quatData);
	void AddField(const resFieldDescriptionShortcut& fieldDesc, const ddrDdbContainer& ddbCont,
		resFieldDataInt& fieldData);
	void AddField(const resFieldDescriptionShortcut& fieldDesc, const ddrDdbContainer& ddbCont,
		resFieldDataBool& fieldData);
	void AddField(const resFieldDescriptionShortcut& fieldDesc, const ddrDdbContainer& ddbCont,
		resFieldDataEnm& fieldData);

	void AddField(
		const resFieldDescription& fieldDesc,
		const resFieldDataFloat& fieldData
	);

	// Consolidated read methods

//     resField* ConstField(const QString& variable,
//			   resOutputPositionEnm position,
//			   const odiKBaseInstanceShortcut instance,
//			   int locationIndex,
//			   const odiKElementClassShortcut elClass) const;

	resTensorFlt* ConstGetTensorField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resVectorFlt* ConstGetVectorField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resQuaternionFlt* ConstGetQuaternionField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resMatrixFlt* ConstGetMatrixField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;


	resScalarFlt* ConstGetScalarField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass,
		bool facetSensitve = false,
		int facetNo = 1) const;

	void GatherSurfaceRegion(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass,
		int& numFaceLists,
		bmeFEMFaceList**& faceListArray) const;
	resScalarFlt* ConstGetSurfaceField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass,
		bool facetSensitive = false,
		int facetNo = 1) const;
	resVectorFlt* ConstGetSurfaceVectorField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;
	resScalarFlt* ConstGetElemFaceField(const cowListInt& fieldList,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass,
		bool facetSensitive = false,
		int facetNo = 1) const;
	resVectorFlt* ConstGetSurfaceNodalVectorField(const cowListInt& fieldList,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;
	resVectorFlt* ConstGetElemFaceVectorField(const cowListInt& fieldList,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;
	void GatherSurfaceRegion(const cowListInt& fieldList,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass,
		int& numFaceLists,
		bmeFEMFaceList**& faceListArray) const;
	resScalarFlt* ConstGetElemFaceIntPointField(const cowListInt& fieldList,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;
	resScalarFlt* ConstGetContactField(const cowListInt& fieldList,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resTensorDbl* ConstGetTensorDoubleField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resVectorDbl* ConstGetVectorDoubleField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resQuaternionDbl* ConstGetQuaternionDoubleField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resScalarDbl* ConstGetScalarDoubleField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resScalarInt* ConstGetScalarIntField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resScalarBool* ConstGetScalarBooleanField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	resEnumeration* ConstGetEnumerationField(const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut instance,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;


	// Straight retrieval methods

	resFieldContainer& GetField() { return fieldMap; }
	const resFieldContainer& ConstGetField() const { return fieldMap; }

	resField& GetField(int key);

	resTensorFlt& GetTensorField(int key);
	resTensorDbl& GetTensorDoubleField(int key);

	resVectorFlt& GetVectorField(int key);
	resVectorDbl& GetVectorDoubleField(int key);

	resQuaternionFlt& GetQuaternionField(int key);
	resQuaternionDbl& GetQuaternionDoubleField(int key);

	resMatrixFlt& GetMatrixField(int key);

	resScalarFlt& GetScalarField(int key);
	resScalarDbl& GetScalarDoubleField(int key);

	resScalarInt& GetScalarIntField(int key);
	resScalarBool& GetScalarBooleanField(int key);

	resEnumeration& GetEnumerationField(int key);

	const resField& ConstGetField(int key) const;

	const resTensorFlt& ConstGetTensorField(int key) const;
	const resTensorDbl& ConstGetTensorDoubleField(int key) const;

	const resVectorFlt& ConstGetVectorField(int key) const;
	const resVectorDbl& ConstGetVectorDoubleField(int key) const;

	const resQuaternionFlt& ConstGetQuaternionField(int key) const;
	const resQuaternionDbl& ConstGetQuaternionDoubleField(int key) const;

	const resMatrixFlt& ConstGetMatrixField(int key) const;

	const resScalarFlt& ConstGetScalarField(int key) const;
	const resScalarDbl& ConstGetScalarDoubleField(int key) const;

	const resScalarInt& ConstGetScalarIntField(int key) const;
	const resScalarBool& ConstGetScalarBooleanField(int key) const;

	const resEnumeration& ConstGetEnumerationField(int key) const;

	bool LookupField(int key) const;

	// This returns a list of all fields which have the same key.
	// The list will be empty if there are no matching fields.
	const resTreeString1DArrayListInt& VariableSortList() const { return  fieldSort; }

	cowListInt  FieldList(
		const QString& key) const;
	cowListInt  FieldList(
		const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut partInst,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	virtual resFieldFrame* Copy() const;
	// For dynamic casting only
	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

public: // Database interface
	resFieldFrame(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	static void Dtor(clsIntCOW* cow);
	static void InitializeMetadata(clsClassRegistrar& reg);
	virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
	resFieldContainer fieldMap; // 8

	// This is a list of all fields which have the same key.
	resTreeString1DArrayListInt fieldSort; // 88

	// Indicates whether the fieldSort is the old-style
	// (i.e. uses only variableLabel as key)
	bool oldFieldSort; // 168

	// Use these methods to build the key for use when looking up an entry
	// in the VariableSortList.
	QString BuildKey(const resFieldDescription& fieldDesc);
	QString BuildKey(
		const QString& variable,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut partInst,
		int locationIndex,
		const odiKElementClassShortcut elClass) const;

	void AppendVariable(const resFieldDescription& fieldDesc);

	clsUid m_ClsUid;
};

COWCOW2_DECL(resFieldFrame, cowVirtual);

#endif
