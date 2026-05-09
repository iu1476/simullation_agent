#ifndef FE_DdbSet_h
#define FE_DdbSet_h


#include <QHash>

class FEDdbSubset;

class FEDdbSet
{
public:
	FEDdbSet(const int sIndex, const QString& label, const int setType, const bool Internal, bool Unsorted = false);
	~FEDdbSet();

public:
	bool Ok() const { return constructionOk; }

	// Number of Subsets
	int NumSubsets() const { return numSubset; }

	const QString& Label() const { return setLabel; }

	FEDdbSubset* SubSet(int index) const;
	FEDdbSubset* SubSet(const int classIndex, int subsetType) const;

	void AddSubset(const QString& instanceName, const int classIndex,
		const QVector<int> members,
		int subsetType = 9,
		bool unsorted = false);

	int SetIndex() const { return setIndex; }
	int SetType() const { return  setType; }
	bool InternalSet() const { return internalSet; }
	bool UnsortedSet() const { return unsorted; }

	// Needed for shortcuts to work
	QHash<int, FEDdbSubset*>& SubsetList() { return subsetList; }
	const QHash<int, FEDdbSubset*> & ConstSubsetList() const { return subsetList; }

private:
	int setIndex;
	bool constructionOk;
	QString setLabel;

	int numSubset;
	int setType;
	bool internalSet;
	bool unsorted;

	QHash<int, FEDdbSubset*> subsetList;
};
#endif // !FE_DdbSet_h
