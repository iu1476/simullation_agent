/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupCatIntObj_h
#define dgbKDisplayGroupCatIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>
#include <expEnums.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//

class dgbKDisplayGroupCatIntObj : public omuDictIntObjStrABC
{
public:
	// Constructors, Destructor
	dgbKDisplayGroupCatIntObj(const omuShortcut&, expDgTypeEnm);
	dgbKDisplayGroupCatIntObj(const dgbKDisplayGroupCatIntObj& copy);
	~dgbKDisplayGroupCatIntObj();

	// Used for dynamic typing.
	static const char* TypeName();

	//
	// Mapping (dictionary) Interface
	//

	// Get the length of the map
	int Length() const;

	// Get a value based on the key (i.e dictionary['key'])
	omuPrimitive* Subscript(const QString& key) const;

	// Assign to a key in the dictionary (i.e. dictionary['key']=5)
	// This operation is not allowed
	int Assign(const QString& key,
		omuPrimitive* value);

	// remove a key (i.e. del dictionary['key'])
	// This operation is not allowed
	int Remove(const QString& key);

	cowListString Keys() const;

	// Rename a key.
	omuPrimitive* ChangeKey(
		const QString& oldKey,
		const QString& newKey
	);

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	virtual omuPrimitive* Summary() const;

private:
	expDgTypeEnm dgType;
};

#endif // #ifdef dgbKDisplayGroupCatIntObj_h