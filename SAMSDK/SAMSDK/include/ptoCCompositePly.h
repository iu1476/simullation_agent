/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
#ifndef ptoCCompositePly_h
#define ptoCCompositePly_h

// Begin local includes
#include <clsTypeAdapter.h>
#include <clsUid.h>
#include <cowArrayCOW.h>
#include <dtmCDatumRef.h>
#include <omuPrimEnum.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <typTypeTag.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
class pntPrettyPrint;

class ptoCCompositePly
{
public:
	ptoCCompositePly();
	~ptoCCompositePly();

	virtual ptoCCompositePly* Copy() const;
	ptoCCompositePly* DeepCopy() const
	{
		return (ptoCCompositePly*)DDBDeepCopyPtr(this, DynTypeId());
	}
	enum ptoCRelativeOrientationType { CSYS, SPECIFY_ORIENT, ORIENT_FIELD, ANGLE_0, ANGLE_45, ANGLE_90, ANGLE_NEG45 };
	enum ptoCThicknessType { SPECIFY_THICK, FIELD_THICK };
	enum axisEnm { AXIS_1, AXIS_2, AXIS_3 };
	enum additionalRotTypeEnum { ROTATION_NONE, ROTATION_ANGLE, ROTATION_FIELD };

	rgnCRegion region; // 8
	QString material; // 128, 16; 136, 17
	QString plyName; // 144, 18; 152, 19
	QString orientationField; // 160, 20; 168, 21
	QString thicknessField; // 176, 22; 184, 23
	QString addlRotField; // 192, 24; 200, 25
	double orientValue; // 208, 26
	double thickness; // 216, 27
	double angle; // 224, 28
	axisEnm axis; // 232, 58
	int numIntPoints; // 236, 59
	bool suppressed; // 240
	ptoCRelativeOrientationType orientType; // 244, 61
	ptoCThicknessType thicknessType; // 248, 62
	dtmCDatumRef orientRef; // 256
	additionalRotTypeEnum addlRotType; // 328, 82

	// static data members
	static const char* containerCmd();
	static const char* constructorCmd();
	static const char* setValuesCmd();
	static const char* regionCmd();
	static const char* materialCmd();
	static const char* plyNameCmd();
	static const char* orientationFieldCmd();
	static const char* thicknessFieldCmd();
	static const char* orientationValueCmd();
	static const char* thicknessCmd();
	static const char* numIntPointsCmd();
	static const char* suppressedCmd();
	static const char* suppressCmd();
	static const char* resumeCmd();
	static const char* orientationTypeCmd();
	static const char* thicknessTypeCmd();
	static const char* orientationCmd();
	static const char* addlRotFieldCmd();
	static const char* addlRotTypeCmd();
	static const char* axisCmd();
	static const char* angleCmd();
	static ptoCRelativeOrientationType GetOrientationTypeFromInt(const int value);
	static int GetIntFromOrientationType(const ptoCRelativeOrientationType);

	bool IsSuppressed() const { return suppressed; }
	void Suppress() { suppressed = true; };
	void Resume() { suppressed = false; };
	rgnCRegionList Regions(rgnCRegionType) const;
	void AssertValid() const;
	// Messaging/database interface
	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

	ptoCCompositePly(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	static void CowDtor(clsIntCOW* cow);
	virtual void DBWrite(const clsWriteVisitor& wv) const;
	static void InitializeMetadata(clsClassRegistrar& reg);

private:
	clsUid m_ClsUid;
};

typedef omuPrimEnum<ptoCCompositePly::ptoCRelativeOrientationType, 1> ptoCRelativeOrientationTypeConst;
typedef omuPrimEnum<ptoCCompositePly::ptoCThicknessType, 1> ptoCThicknessTypeConst;
typedef omuPrimEnum<ptoCCompositePly::axisEnm, 1> ptoCCompositePlyAxisConst;
typedef omuPrimEnum<ptoCCompositePly::additionalRotTypeEnum, 1> ptoCPlyAddlRotTypeConst;

COWARRAYCOW2_DECL(ptoCCompositePly, cowVirtual);

pntPrettyPrint& operator<<(pntPrettyPrint& pp, const ptoCCompositePly* ptr);
pntPrettyPrint& operator<<(pntPrettyPrint& pp, const ptoCCompositePly& obj);

CLSTYPEADAPTER_DECL(ptoCCompositePly, ptoCCompositePlyAdapter);

#endif