/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: SMAPltCurveData.h
// 
// Description:
//
//     This is the abstract class defining access methods for curve data.
//

#ifndef SMAPltCurveData_h
#define SMAPltCurveData_h

#include <assert.h>
//
// Begin Local Includes
//

#include <SMAPltAxisDir.h>
#include <SMAPltDataTypeEnm.h>
#include <SMAPltQuantityType.h>

class QString;

//

/** \brief CurveData is the abstract base class for accessing curve data
 *
 * \par Ideology:
 * - A curvedata object is reference counted.
 * - The curvedata has a unit associated to each direction.
 * - The curve may have 1, 2 or 3 directions and a linked direction. If it 
 *     has one direction, the abscissa is supposed to be the index. 
 * - The linked direction can be ordered. (i.e used for holding on to time
 *     for animating combined curves.) 
 * - The linked direction can be real or int
 * - The ordinate for 2D and the depth for 3D can be a vector or complex value
 * - The current invariant method defines the float value returned when accessing complex or vector data with float methods.
 * 
 * Questions
 * ---------
 * -# Do we need a general mechanism for attributes - or leave this to derived 
 *    classes ??
 * -# Description -> string, int, float
 * -# How do we distinguish specifics ? node#, part ... 
 * -# How do we handle complex/vector data & range - cf. odm_Util::getComplexFunc
 */

//
// Class definition
//

class SMAPltCurveData 
{
public:
    /// Create an CurveData object. 
    SMAPltCurveData( );
    /// Copy a CurveData object 
    SMAPltCurveData( const SMAPltCurveData & );
    virtual ~SMAPltCurveData();

    /// Get Dataflags
    virtual int dataFlags() const = 0;
    
    /// Get Number of Abscissa values
    virtual int numAbscissa() const;

    /// Get Abscissa Unit
    virtual const SMAPltQuantityType* constAbscissaUnit() const;

    /// Get Abscissa Unit
    virtual SMAPltQuantityType* abscissaUnit();
    /// Set Abscissa Unit
    virtual void setAbscissaUnit(SMAPltQuantityType* unit);
    
    /** \brief Get Abscissa Range
     *
     * \return false if the abscissa values do not define a valid range
     */
    /*todo
    virtual bool abscissaRange(float &min,    ///< min abscissa value
			       float &max     ///< max abscissa value
			      ) const = 0;

    /// Get Number of Ordinate values
    virtual int numOrdinate(int aIdx = 0      ///< index for abscissa
			   ) const;

    virtual QString description(bool forSummary) const = 0;

    /// Get Ordinate Unit
    virtual const SMAPltQuantityType* constOrdinateUnit() const;
    /// Get Ordinate Unit
    virtual SMAPltQuantityType* ordinateUnit();
    /// Set Ordinate Unit
    virtual void setOrdinateUnit(SMAPltQuantityType* unit);
    */
    /** \brief Get Ordinate Range
     *
     * \return false if the ordinate values do not define a valid range
     */
    virtual bool ordinateRange(float& min,    ///< min ordinate value
			       float& max     ///< max ordinate value
			      ) const = 0;
    
    /// Get Number of Depth values
    virtual int numDepth() const;

    /*todo
    /// Get Depth Unit
    virtual const SMAPltQuantityType* constDepthUnit() const;
    /// Get Depth Unit
    virtual SMAPltQuantityType* depthUnit();
    /// Set Depth Unit
    virtual void setDepthUnit(SMAPltQuantityType* unit);
    */

    /** \brief Get Depth Range
     *
     * \return false if the depth values do not define a valid range
     */
    //virtual bool depthRange(float& min,    ///< min depth value
			 //   float& max     ///< max depth value
			 //  ) const;
	    
    /// Get Number of Linked values
    //virtual int numLinked() const;

    ///// Get Linked Unit
    //virtual const SMAPltQuantityType* constLinkedUnit() const;
    ///// Get Linked Unit
    //virtual SMAPltQuantityType* linkedUnit();
    ///// Set Linked Unit
    //virtual void setLinkedUnit(SMAPltQuantityType* unit);
    
    /** \brief Get Linked Range
     *
     * \return false if the linked values do not define a valid range
     */
    //virtual bool linkedRangeF(float& min,   ///< min linked value
			 //     float& max    ///< max linked value
			 //    ) const;

    /** \brief Get Linked Range
     *
     * \return false if the linked values do not define a valid range
     */
    //virtual bool linkedRangeI(int& min,   ///< min linked value
			 //     int& max    ///< max linked value
			 //    ) const;

    /// Get Legend Label
    virtual const QString &legendLabel() const = 0;

    /** \brief Get the abscissa value at index  - valid for 1D/2D Curves 
     *
     *  \return value at index 0 if idx < 0
     *  \return value at maximum index if idx >= numAbscissa
     *  \return 0. if numAbscissa = 0
     */
   // virtual float getAbsc(int idx         ///< index 
			//) const;
    
    /** \brief Get the ordinate value at index  - valid for 1D/2D Curves 
     *
     *  \return value at index 0 if idx < 0
     *  \return value at maximum index if idx >= numAbscissa
     *  \return 0. if numAbscissa = 0
     */
   // virtual float getOrd(int idx         ///< index 
			//) const;

    /** \brief Get abscissa and ordinate values at index - valid for 1D/2D Curves 
     *
     *  absc and ord equal values at index 0 if idx < 0
     *  absc and ord equal values at maximum index if idx >= numAbscissa
     *  absc and ord equal 0. if numAbscissa = 0
     *  \return false if the index is not in the valid range
     *  \return false if the curve type is a 3D Surface
     *  \return the current invariant for complex or vector data
     */
    //virtual bool val2(int idx,       ///< common index for abscissa and ordinate
		  //    float& absc,   ///< abscissa value	
		  //    float& ord     ///< ordinate value
		  //   ) const;
    
    /** \brief Get abscissa, ordinate and linked values at index - valid for 1D/2D Curves
     *
     *  absc,ord,link equal values at index 0 if idx < 0
     *  absc,ord,link equal values at maximum index if idx >= numAbscissa
     *  absc,ord,link equal 0. if numAbscissa = 0
     *  Converts link to float if link was integer
     *  \return false if the index is not in the valid range
     *  \return false if the curve type is a 3D Surface
     *  \return the current invariant for complex or vector data
     */
   // virtual bool val2LF(int idx,     ///< common index for abscissa and ordinate
			//float& absc, ///< abscissa value	
			//float& ord,  ///< ordinate value
			//float& link  ///< linked value
		 //      ) const;
   // 
    /** \brief Get abscissa, ordinate and linked values at index - valid for 1D/2D Curves 
     *
     *  absc,ord,link equal values at index 0 if idx < 0
     *  absc,ord,link equal values at maximum index if idx >= numAbscissa
     *  absc,ord,link equal 0. if numAbscissa = 0
     *  Converts link to int if link was a float
     *  \return false if the index is not in the valid range
     *  \return false if the curve type is a 3D Surface
     *  \return false if the linked value is a float
     *  \return the current invariant for complex or vector data
     */
   // virtual bool val2LI(int idx,     ///< common index for abscissa and ordinate
			//float& absc, ///< abscissa value	
			//float& ord,  ///< ordinate value
			//int& link    ///< linked value
		 //      ) const;
    
    /** \brief Get abscissa, ordinate and depth value for a 3D curve  
     *
     *  absc,ord,depth equal values at index 0 if idx < 0
     *  absc,ord,depth equal values at maximum index if idx >= numAbscissa
     *  absc,ord,depth equal 0. if numAbscissa = 0
     *  \return false if the index is not in the valid range
     *  \return false if the curve type is a 3D Surface or a 2D/1D Curve
     */
    //virtual bool val3(int idx,       ///< common index for abscissa and ordinate
		  //    float& absc,      ///< abscissa value	
		  //    float& ord,       ///< ordinate value
		  //    float& depth      ///< depth value
		  //   ) const;
    
    /** \brief Get abscissa, ordinate, depth and Linked value for a 3D curve  
     *
     *  absc,ord,depth equal values at index 0 if idx < 0
     *  absc,ord,depth equal values at maximum index if idx >= numAbscissa
     *  absc,ord,depth equal 0. if numAbscissa = 0
     *  Converts the linked value to a float if it is a integer
     *  \return false if the index is not in the valid range
     *  \return false if the curve type is a 3D Surface
     */
    //virtual bool val3LF(int idx,      ///< common index for abscissa and ordinate 
		  //      float& absc,  ///< abscissa value	
		  //      float& ord,   ///< ordinate value
		  //      float& depth, ///< depth value
		  //      float& link   ///< linked value
		  //     ) const;
    
    /** \brief Get abscissa, ordinate, depth and Linked value for a 3D curve  
     *
     *  absc,ord,depth equal values at index 0 if idx < 0
     *  absc,ord,depth equal values at maximum index if idx >= numAbscissa
     *  absc,ord,depth equal 0. if numAbscissa = 0
     *  Converts the linked value to an integer if it is a float
     *  \return false if the index is not in the valid range
     *  \return false if the curve type is a 3D Surface
     */
   // virtual bool val3LI(int idx,      ///< common index for abscissa and ordinate 
			//float& absc,  ///< abscissa value	
			//float& ord,   ///< ordinate value
			//float& depth, ///< depth value
			//int& link     ///< linked value
			//) const;
    /** \brief Get the abscissa, ordinate and depth value for a surface  
     *
     *  absc,ord,depth equal values at index 0 if for the index < 0
     *  absc,ord,depth equal values at maximum index if the idx >= numValues
     *  absc,ord,depth equal 0. if numAbscissa/NumOrdinate = 0
     *  \return false if one of the indices is not in the valid range
     *  \return false if the curve type is not a 3D Surface
     */
    //virtual bool valS(int idxA,         ///< abscissa index
		  //    int idxO,         ///< ordinate index
		  //    float& absc,      ///< abscissa value	
		  //    float& ord,       ///< ordinate value
		  //    float& depth      ///< depth value
		  //   ) const;

    /** \brief Get the abscissa, ordinate, depth and linked value for a surface 
     *
     *  absc,ord,depth equal values at index 0 if for the index < 0
     *  absc,ord,depth equal values at maximum index if the idx >= numValues
     *  absc,ord,depth equal 0. if numAbscissa/numOrdinate = 0
     *  Converts the linked value to a float if it is a integer
     *  \return false if one of the indices is not in the valid range
     *  \return false if the curve type is not a 3D Surface
     */
   // virtual bool valSLF(int idxA,       ///< abscissa index
			//int idxO,       ///< ordinate index
			//float& absc,    ///< abscissa value	
			//float& ord,     ///< ordinate value
			//float& depth,   ///< depth value
			//float& link     ///< linked value
			//) const;
    /** \brief Get the abscissa, ordinate, depth and linked value for a surface 
     *
     *  absc,ord,depth equal values at index 0 if for the index < 0
     *  absc,ord,depth equal values at maximum index if the idx >= numValues
     *  absc,ord,depth equal 0. if numAbscissa/numOrdinate = 0
     *  Converts the linked value to an integer if it is a float
     *  \return false if one of the indices is not in the valid range
     *  \return false if the curve type is not a 3D Surface
     */
   // virtual bool valSLI(int idxA,       ///< abscissa index
			//int idxO,       ///< ordinate index
			//float& absc,    ///< abscissa value	
			//float& ord,     ///< ordinate value
			//float& depth,   ///< depth value
			//int& link       ///< linked value
		 //      ) const;

   // /// \brief Get the index for the nearest linked value
   // virtual int getIdxAF(float link        ///<Linked value to search for
			//) const;

    /// \brief Get the index for the nearest linked value
   // virtual int getIdxAI(int link          ///<Linked value to search for
			//) const;
   // 
   // /// \brief Get the indices for the nearest linked value
   // virtual int getIdxAOF(float link  ,    ///<Linked value to search for
			//  int&  idxA,      ///<Abscissa index
			//  int&  idxO       ///<Ordinate index 
			// ) const;

    /// \brief Get the indices for the nearest linked value
    //virtual int getIdxAOI(int link  ,      ///<Linked value to search for
			 // int&  idxA,      ///<Abscissa index
			 // int&  idxO       ///<Ordinate index 
			 //) const;

    ///// \brief Set linked index for subsequent call to val* methods - valid when the curve/surface set changes per linked value.
    //virtual void setIdxL(int idxL  ///<Index of current link value
		  //      ); 
    
    /// \brief Set linked value for subsequent call to val* methods - valid when the curve/surface set changes per linked value.
    //virtual void setValLF(float link ///<Index of current link value
			 //);
    //
    ///// \brief Set linked value for subsequent call to val* methods - valid when the curve/surface set changes per linked value.
    //virtual void setValLI(int link ///<Index of current link value
			 //);

    /** \brief Computes the animation Index - 
     *
     *   This method is only valid for 2D curves
     */
    //virtual int computeAnimIndex(float animVal  ///< current animation value
		  //  )const;

    /// Increment the reference counter.  Returns the new value.
    int incRef() const { return ++m_nReferences; }

    /// Decrement the reference counter.  Returns the new value.
    int decRef() const { assert(m_nReferences>0); return --m_nReferences; }
    
    /// Gets the reference counter. 
    int ref() const { return m_nReferences; }

private:

    mutable int     m_nReferences;	 ///< Reference count
};

#endif  // #ifdef SMAPltCurveData_h
