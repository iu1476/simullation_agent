#ifndef FE_DdbPartInstance_h
#define FE_DdbPartInstance_h



#include <QString>
#include <QVector>
#include <QHash>

class FEDdbPart;
class FEDdbSet;

class FEDdbPartInstance
{
public:
	FEDdbPartInstance(const QString& name, FEDdbPart* object = 0);
	~FEDdbPartInstance();

public:
	const FEDdbPart* getPart() const;
	const QHash<int, FEDdbSet*>& getSetList() const { return setList; }
public:
	FEDdbSet* Nset(const QString& name, const QVector<int>& labels, bool internal = false, bool unsorted = false);
	FEDdbSet* Elset(const QString& name, const QVector<int>& labels, bool internal = false);

public:
	QString name;

private:
	FEDdbPart* part;
	QHash<int, FEDdbSet*> setList;
};

#endif