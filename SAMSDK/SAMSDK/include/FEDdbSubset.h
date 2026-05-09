#ifndef FE_DdbSubset_h
#define FE_DdbSubset_h


#include <QVector>
#include <QString>
class FEDdbSubset
{
public:
	FEDdbSubset(const QString& instanceName, const int classIndex, const int subsetIndex, const int setIndex,
		int type, bool unsorted, const QVector<int>& members);

	// Default constructor needed for object materialization
	FEDdbSubset();

	virtual ~FEDdbSubset();

public:

	const QString& InstanceName() const { return instanceName; }

	bool  Ok() const { return constructionOk; }
	bool  UnsortedSubset() const { return unsorted; }

	int SetIndex() const { return setIndex; }
	int SubsetIndex() const { return subsetIndex; }
	int NumItems() const { return idArray.size(); }
	int ClassIndex() const { return classIndex; }
	int SubsetType() const { return subsetType; }

	void SetClassIndex(int ci) { classIndex = ci; }
	void SetSubsetType(int sst) { subsetType = sst; }

	QVector<int> GetMembers() const { return idArray; }

protected:

	bool constructionOk;
	bool unsorted;

	QVector<int> idArray;

	QString instanceName;
	int subsetType;
	int setIndex;
	int subsetIndex;
	int classIndex;

private:
	bool safeTable;

};

#endif