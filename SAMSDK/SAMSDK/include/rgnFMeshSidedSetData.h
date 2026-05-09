#ifndef rgnFMeshSidedSetData_h
#define rgnFMeshSidedSetData_h

#include <rgnFMeshSetData.h>

class rgnFMeshSidedSetData : public rgnFMeshSetData
{
public:
	rgnFMeshSidedSetData(const gdyCompositeHitSet&, rgnCDimBits dim = rgnC_THREE_DIM);
	rgnFMeshSidedSetData(rgnCDimBits dim = rgnC_THREE_DIM);
	rgnFMeshSidedSetData(const rgnFMeshSetData&);
	virtual ~rgnFMeshSidedSetData();

	rgnFMeshSidedSetData& operator=(const rgnFMeshSidedSetData&);

public:
	virtual rgnFMeshSetData* Copy() const;

public:
	// Messaging/Database interface
	rgnFMeshSidedSetData(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

public:
	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

public:
	virtual const QString IdMapSuffix() const;
	virtual void Print(aioostream&) const;          // print details

public:
	virtual bool IsSurfaceData() const;
	virtual void UpdateSetTypeBits();

	virtual rgnFMeshSetData* EmptyCopy() const;

public:
	void UpdateSurfaceOrientation(uint, const gmeMesh*, const gmeRegenerationData*, bool = false);
	void UpdateSurfaceTypes(const cowMapInt2ListInt& idMap);
public:
	static gdySurfType ConvertFaceCodeToSurfType(int code, bool);
	static int ConvertSurfTypeToFaceCode(gdySurfType surfType, bool);

private:
	clsUid m_ClsUid; // 128, 128
};

#endif // !rgnFMeshSidedSetData_h
