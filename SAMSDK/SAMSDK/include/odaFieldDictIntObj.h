/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaFieldDictIntObj.h
// 
// Description:
//    Defines an Interface Object that supports ODB API interface
//


#ifndef odaFieldDictIntObj_h
#define odaFieldDictIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <odbFieldOutputRepository.h>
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
class odaFieldDictIntObj : public omuDictIntObjStrABC
{
public:
    odaFieldDictIntObj(const odaShortcut &sc, odbFieldOutputRepository& );
    odaFieldDictIntObj(const odaFieldDictIntObj&  copy );
    ~odaFieldDictIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive *Subscript(	// get a value based on the key
	const QString &key 	// i.e dictionary['key']
    ) const; 
	
    int Assign(			// assign to a key in the dictionary
	const QString &key,	// i.e. dictionary['key']=5
	omuPrimitive *value );   // not allowed
	

    int Remove(			// remove a key
	const QString &key);	// i.e. del dictionary['key']
				// not allowed

    // Rename a key.
    omuPrimitive*  ChangeKey( const QString  &oldKey,
			       const QString  &newKey );

    //omuPrimList *    Values() const;
    cowListString    Keys() const;
    //virtual omuPrimitive *Items() const ;
    virtual bool HasKey(const QString &key) const;
    omuPrimitive * Summary() const;


    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;
    
    const omuShortcut &BaseShortcut() const { return shortcut;}

private:
    odbFieldOutputRepository _map;
    odaShortcut shortcut;
};

#endif  // #ifdef odaFieldDictIntObj_h
