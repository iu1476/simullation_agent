/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odpKOdbDataDictIntObj
// 
// Description: Defines an Interface Object that supports 
//              session.odbOptions['name']
//              This interface represents a proxy to
//              access non persistent odm_Model data
//


#ifndef odpKOdbDataDictIntObj_h
#define odpKOdbDataDictIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//

class odpKOdbDataDictIntObj : public omuDictIntObjStrABC
{
public:

    // Constructors, Destructor
    odpKOdbDataDictIntObj( const omuShortcut&);
    odpKOdbDataDictIntObj( const odpKOdbDataDictIntObj&  copy );
    ~odpKOdbDataDictIntObj();

    // Used for dynamic typing.
    static const char*  TypeName();

    //
    // Mapping (dictionary) Interface
    //

    // Get the length of the map
    int Length() const;

    // Get a value based on the key  (i.e dictionary['key'])
    omuPrimitive *Subscript( const QString &key ) const;
    
    // Assign to a key in the dictionary  (i.e. dictionary['key']=val)
    // This operation is not allowed
    int Assign( const QString &key,
		omuPrimitive *value );

    // remove a key (i.e. del dictionary['key'])
    // This operation is not allowed
    int Remove(	const QString &key );

    cowListString  Keys() const;

    // Rename a key
    // This operation is not allowed
    omuPrimitive*  ChangeKey( const QString  &oldKey,
			       const QString  &newKey );

    omuPrimitive *Summary() const;

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive  *Copy () const;

private:
};

#endif  // #ifdef odpKOdbDataDictIntObj_h

