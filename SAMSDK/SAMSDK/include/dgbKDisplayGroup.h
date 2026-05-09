/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroup_h
#define dgbKDisplayGroup_h

//
// Begin Local includes
//
#include <dgbKDisplayGroupSubject.h>
#include <expEnums.h>
#include <omuShortcut.h>

//
// SECTION: Forward declarations
//
class expExpTree;
class expLeaf;
class expLeafState;
class dgbKDisplayGroupCat;

//
// SECTION: Class definition
//

class dgbKDisplayGroup : public dgbKDisplayGroupSubject
{
	friend class dgbKDisplayGroupCat;

public:

	bool operator== (const dgbKDisplayGroup& dgRhs);
	bool operator!= (const dgbKDisplayGroup& dgRhs);

	void ProcessAll(expLeafState* leafState) const;
	void ProcessTop(expLeafState* leafState) const;

	const expExpTree* ExpTree() const { return _expTree; }

	void SetDgType(expDgTypeEnm val) { _dgType = val; }
	expDgTypeEnm GetDgType() const { return _dgType; }

	void SetDisplayGroupName(const QString& groupName) { _groupName = groupName; }
	const QString& DisplayGroupName() const { return _groupName; }

	// Debug printout of group and expression tree
	QString Print() const;

	// Update displayGroup due to modifications to entities
	bool IsChangeable() const;
	bool IsDefault() const;
	bool HasDatumLeaf() const;
	bool HasRefPtLeaf() const;
	bool HasElemLeaf()const;
	bool HasGeomLeaf()const;
	bool UpdateTree();
	bool UpdateTreeForCsys(const QString& name);
	bool Update();
	bool StatusChanged();

	void Replace(expLeaf* leaf);
	void Add(expLeaf* leaf);
	void Remove(expLeaf* leaf);
	void Either(expLeaf* leaf);
	void Intersection(expLeaf* leaf);
	void Negate();
	void Undo();
	void Redo();
	bool CanUndo() const;
	bool CanRedo() const;

	void SetUserDefined(bool val) { userDefined = val; }
	void SetSystemDefined(bool val) { systemDefined = val; }
	bool UserDefined() const { return userDefined; }
	bool SystemDefined() const { return systemDefined; }

	void SetIsUpdateable(bool val) { isUpdateable = val; }

	bool CheckNameValidity(const QString&) const;

	void SetModelSC(const omuShortcut& sc) { modelSC = sc; }
	void SetPoSC(const omuShortcut& sc) { poSC = sc; }
	const omuShortcut& ModelSC() const { return modelSC; }
	const omuShortcut& PoSC() const { return poSC; }

private:
	QString   _groupName; // 40, 5; 48, 6 Display group name
	expExpTree* _expTree; // 56, 7 Expression tree
	expDgTypeEnm _dgType; // 64, 16 display group base module (part, assy, or vis)

	omuShortcut modelSC; // 72
	omuShortcut poSC; // 96

	bool userDefined; // 120
	bool systemDefined; // 121
	bool isUpdateable; // 122

	double current_ts; // 128, 16

	// only update timestamp after updating dg
	void UpdateTs();

	// can only be created and destroyed via dgCat
	dgbKDisplayGroup(const QString& name, expLeaf* leaf);
	dgbKDisplayGroup(const dgbKDisplayGroup& copy);
	~dgbKDisplayGroup();

	// secret
	dgbKDisplayGroup();
	const dgbKDisplayGroup& operator=(const dgbKDisplayGroup& dg);

	// Check to see if this is an unnamed dg
	bool IsUnnamed() const;
};

#endif // #ifndef dgbKDisplayGroup_h