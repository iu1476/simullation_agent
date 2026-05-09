#ifndef odmStatusSet_h
#define odmStatusSet_h

//
// SECTION: System includes
//

//
// Begin Local includes
//

#include <aioiostream.h>
#include <odmBaseDataSet.h>
#include <bmeFEMElemList.h>
#include <utlBtreeString2Ptr.h>

//
// SECTION: Forward declarations
//

class odmFrame;
class odmDataSet;

//
// SECTION: Class definition
//

class odmStatusDG
{
public:
	odmStatusDG(const QString& name) 
		:	m_dgName(name)
	{
		// do nothing
	}

	virtual ~odmStatusDG();

	int Compare(const odmStatusDG& statDG)
	{
		return QString::compare(m_dgName, statDG.Name());
	}

	const QString& Name() const { return m_dgName; }

protected:
	QString m_dgName; // 8, 1; 16, 2
};

class odmStatusSet : public odmBaseDataSet 
{
public:
	odmStatusSet(const odmFrame& parent,
		const odmDataSet& statusData,
		float statusMin,
		float statusMax,
		bool statusInside,
		const odmStatusSet* excludedElems = NULL);
	odmStatusSet(const bmeMesh*);

	~odmStatusSet();
	const bmeFEMElemList& getElementList() const
	{
		return *m_statusElements;
	}

	void SetElement(uint elemIndex) {
		if (m_statusElements)
			m_statusElements->SetBit(elemIndex);
	}

	void AdoptStatusDG(odmStatusDG* statDG);
	void DeleteStatusDG(const QString& name);
	const odmStatusDG* ConstGetStatusDG(const QString& name) const
	{
		return static_cast<const odmStatusDG*>
			(m_statusDGTree.ConstGet(name));
	}
	odmStatusDG* GetStatusDG(const QString& name)
	{
		return static_cast<odmStatusDG*>(m_statusDGTree.Get(name));
	}

private:
	bmeFEMElemList* m_statusElements; // 16, 2
	utlBtreeString2Ptr m_statusDGTree; // 24
};


#endif //#ifndef odmStatusSet_h