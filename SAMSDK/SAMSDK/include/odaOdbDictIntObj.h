/* -*- mode: c++ -*- */
#ifndef odaOdbDictIntObj_h
#define odaOdbDictIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <odbOdbRepository.h>
#include <odaShortcut.h>
#include <omuDictIntObjInst.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//
class odaOdbDictIntObj : public omuDictIntObjStrABC
{
public:
	odaOdbDictIntObj(const omuShortcut&, odbOdbMap&, odaShortcut::rootEnm);
	odaOdbDictIntObj(const odaOdbDictIntObj& copy);
	~odaOdbDictIntObj();

	// used for dynamic typing.
	static const char* TypeName();

	// Mapping (dictionary) Interface
	//
	int Length() const;		// Get the length of the map

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	omuPrimitive* Subscript(const QString& key) const;

	int Assign(const QString& key, omuPrimitive* value);
	int Remove(const QString& key);

	cowListString Keys() const;

	// Rename a key.
	omuPrimitive* ChangeKey(const QString& oldKey, const QString& newKey);

	//omuPrimList *  Values() const;
	//virtual omuPrimitive *Items() const ;
	virtual bool HasKey(const QString& key) const;

private:
	odbOdbMap& _map; // 584, 73
	odaShortcut::rootEnm rootType; // 592, 148
};

#endif // #ifdef odaOdbDictIntObj_h