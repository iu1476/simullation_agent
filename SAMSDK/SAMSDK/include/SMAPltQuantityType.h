/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// Description:
//
//     The container class for unit definition.
//

#ifndef SMAPltQuantityType_h
#define SMAPltQuantityType_h

#include <assert.h>
//
// Begin Local Includes
//
#include <QString>

//
/**
 * \brief A unit defines the adimensional unit of data
 *
 * \par Ideology:
 * - The unit is an abstract reference counted class implementing 2 virtual methods:
 *    - IsSimilar
 *    - Label
 * - In the long term it should implement virtual methods for unit conversion
 *
 * \par Questions:
 */

//
// Class definition
//

class SMAPltQuantityType 
{
public:
    /// Create a Unit object. 
    SMAPltQuantityType();
    /// Copy a Unit object
    SMAPltQuantityType( const SMAPltQuantityType & );
    virtual ~SMAPltQuantityType();

    /// Get the Unit Label. 
    virtual QString label( ) const = 0 ; 
    
    /// Check if unit is similar - same exponents 
    virtual bool isSimilar(
	const SMAPltQuantityType *pTarget      ///< target object for comparison.
	) const = 0;

    /// Check if data is integer 
    virtual bool isInteger() const = 0;

    /// Increment the reference counter.  Returns the new value.
    int incRef() const { return ++m_nReferences; }

    /// Decrement the reference counter.  Returns the new value.
    int decRef() const { assert(m_nReferences>0); return --m_nReferences; }
    
    /// Gets the reference counter. 
    int ref() const  { return m_nReferences; }
    
private:
    /// operator =: copy values 
    SMAPltQuantityType & operator=(
	const SMAPltQuantityType & src       ///< source object to copy.
	);
    /// Comparison operator: compare Type 
    SMAPltQuantityType & operator==(
	const SMAPltQuantityType & target     ///< target object for comparison.
	) const;
    /// Comparison operator: compare Type
    SMAPltQuantityType & operator!=(
	const SMAPltQuantityType & target     ///< target object for comparison.
	) const;

    // Members:
    mutable int     m_nReferences;   ///< Reference count
};

#endif  // #ifdef SMAPltQuantityType_h


