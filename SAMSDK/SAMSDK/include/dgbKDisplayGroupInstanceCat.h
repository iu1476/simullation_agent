/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupInstanceCat_h
#define dgbKDisplayGroupInstanceCat_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <expEnums.h>

#include <omiBtree.h>
#include <cowListInt.h>
#include <QString>

class dgbKDisplayGroupInstance;
class dgbKDisplayGroup;

// Catalog type defs
typedef dgbKDisplayGroupInstance* dgbKDisplayGroupInstancePtr;
OMIBTREE_DECL(int, dgbKDisplayGroupInstancePtr, dgbKDisplayGroupInstanceMap);

//
// SECTION: Class definition
//

class dgbKDisplayGroupInstanceCat
{
public:
	// Delete a Display Group
	void Remove(int id);

	bool IsMember(int id) const { return map.IsMember(id); }

	virtual bool IsCompatible(expDgTypeEnm) const = 0;

	// Return characteristics of catalog
	int Size() const { return map.Size(); }
	const cowListInt& Keys() const { return list; }

	virtual void DGChanged() = 0;
	virtual void DGDeleted(int id) = 0;
	virtual void DGRenamed();

	virtual void FireQuery() const;

	virtual void SetSpecifiedEntity(bool, bool, bool);
	virtual void SetDisplayEntity(bool, bool, bool, bool, bool);
	virtual void SetEntityChanged(bool, bool);
	virtual void ResetEntityChanged();

	virtual dgbKDisplayGroup* InitializeDG() = 0;

	virtual QString ObserverName() = 0;
	QString SubjectNames();

	// Get a display group by name
	const dgbKDisplayGroupInstance* Retrieve(int id) const;
	const dgbKDisplayGroupInstance* Retrieve(const QString& name) const;
	dgbKDisplayGroupInstance* GetInstance(int id);

	virtual int StepIndex() const;
	virtual bool UserDefStep() const;
	const cowListInt& ActiveSectors() const { return activeSectors; }

	void SetIsUpdateable(bool);

	//
	// Find a display group by attributes
	int Find(dgbKDisplayGroup* displayGroup);
	void SetDgIdsList(const cowListInt& lst) { list = lst; }

	virtual void Synchronize(int, bool);
	void SetLock(int, bool);
	bool GetLock(int);

	virtual ~dgbKDisplayGroupInstanceCat();

protected:
	dgbKDisplayGroupInstanceCat();

	// the id given to the next Display Group created.
	int nextReference; // 8, 2

	// insert dg instance into map
	void Insert(int, dgbKDisplayGroupInstance*);

	virtual void SetLockInMap(const QString&, bool);

	void SetActiveSectors(const cowListInt& val) { activeSectors = val; }

	virtual void ClearAll();

private:
	dgbKDisplayGroupInstanceMap map; // 16
	cowListInt list; // 40
	cowListInt activeSectors; // 72
};

#endif // #ifdef dgbKDisplayGroupInstanceCat_h