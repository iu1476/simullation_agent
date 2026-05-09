/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupIntObj_h
#define dgbKDisplayGroupIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <expKnot.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgbKDisplayGroup;
class dgbKDisplayGroupInstanceCat;

//
// SECTION: Class definition
//

class dgbKDisplayGroupIntObj : public omuInterfaceObj
{
public:
	dgbKDisplayGroupIntObj(const QString& groupName, dgbKDisplayGroupInstanceCat* = 0);
	~dgbKDisplayGroupIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	// needed to support cowList of omuPrimitive cows
	virtual omuPrimitive* Copy() const;

	virtual QString FullRepr() const;

	// Methods
	omuPrimitive* Replace(omuArguments&);
	omuPrimitive* Add(omuArguments&);
	omuPrimitive* Remove(omuArguments&);
	omuPrimitive* Intersect(omuArguments&);
	omuPrimitive* Either(omuArguments&);

	omuPrimitive* UndoLast(omuArguments&);
	omuPrimitive* RedoLast(omuArguments&);

	// Members
	omuPrimitive* GetName() const;
	omuPrimitive* GetModule() const;
	omuPrimitive* GetModelName() const;
	omuPrimitive* GetPartName() const;
	omuPrimitive* GetCanUndo() const;
	omuPrimitive* GetCanRedo() const;
	omuPrimitive* GetRootKnot() const;

	const dgbKDisplayGroup* ConstDisplayGroup() const;
	dgbKDisplayGroup* DisplayGroup();

private:

	QString dgName; // 584, 73; 592, 74
	dgbKDisplayGroupInstanceCat* dgInstCat; // 600, 75

	// Generic method called by the action methods.
	omuPrimitive* ProcessArgs(omuArguments&, expActionEnm action);

	dgbKDisplayGroupIntObj(const dgbKDisplayGroupIntObj&);
};

#endif // #ifdef dgbKDisplayGroupIntObj_h