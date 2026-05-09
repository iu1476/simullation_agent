#ifndef odmModelAccess_h
#define odmModelAccess_h

#include <rgnCSetDataList.h>
#include <odiCStepFrameDesc.h>

class omuPrimitive;
class mdlRepository;
class odmModel;
class odmModelData;

class odmModelAccess
{
public:
	odmModelAccess();
	virtual ~odmModelAccess();

public:
	virtual void getModelInfo(QString&, QString&, QString&, bool&) const;
	virtual void getCreationTime(QString&);
	virtual void getModificationTime(QString&);
	virtual int getRfmStatus();

	virtual omuPrimitive* getAsPrimitive() const;

public:
	virtual void buildStepData(odiCStepFrameDescList&);

public:
	void setModel(odmModel* model);

public:
	virtual const rgnCSetData* ConstSetData(const QString&, resSetTypeEnm) const;
	virtual void getStepLabel(int stepIndex, bool userStep, QString& stepLabel) const;
	virtual void getStepDescription(int stepIndex, bool userStep, QString& stepDescription) const;

protected:
	const mdlRepository* m_sections; // 8, 1
	const mdlRepository* m_materials; // 16, 2
	const mdlRepository* m_beamProfiles; // 24, 3
	const mdlRepository* m_constraints; // 32, 4
	/*todo
	const mdlRepository* m_odbDatums; // 40, 5
	const mdlRepository* m_userDatums; // 48, 6
	*/
	const rgnCSetDataList* m_setDataList; // 56, 7
	const rgnCSetDataList* m_elemSetList; // 64, 8
	const rgnCSetDataList* m_internalElemSetList; // 72, 9
	const rgnCSetDataList* m_nodeSetList; // 80, 10
	const rgnCSetDataList* m_internalNodeSetList; // 88, 11
	const rgnCSetDataList* m_surfList; // 96, 12
	const rgnCSetDataList* m_internalSurfList; // 104, 13

	cowListString m_materialList; // 112, 28
	cowListString* m_sectionList; // 144, 18

	cowListString* m_plyList; // 160, 20

	cowListString m_elemTypeList; // 168, 42

	uint m_mask; // 208, 52

	odmModel* m_model; // 216, 27
};

#endif