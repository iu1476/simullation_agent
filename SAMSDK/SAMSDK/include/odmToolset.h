#ifndef odmToolset_h
#define odmToolset_h

#include <omiSingleton.h>
#include <utlBtreeString2Ptr.h>

class odmModel;
class odmModelData;

class odmToolset : public omiSingleton<odmToolset>
{
	friend class omiSingleton<odmToolset>;

public:
	~odmToolset();

public:
	odmModelData* AddDataTreeMember(const odmModel*);
	void RemoveDataTreeMember(const QString&);

	const odmModelData* ConstGetModelData(const QString&) const;
	odmModelData* GetModelData(const QString&);

public:
	void RespondToCloseOdb(const QString&, const QString&);
	void RespondToUpdateOdb(const QString&, const QString&);

public:
	odmModelData* StepFrameDescList(const odmModel*);

private:

	void BuildSectionData(odmModelData*, bool);

private:
	odmToolset();

private:
	utlBtreeString2Ptr m_modelDataMap; // 0, 0
	utlBtreeString2Ptr m_contraintDataMap; // 24
};
#endif