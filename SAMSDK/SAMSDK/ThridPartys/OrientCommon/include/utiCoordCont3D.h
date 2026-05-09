/* -*- mode: c++ -*- */
//////////////////////////////////////////////////////
//
// This class provides a container for 3D coordinates.
// It can store coordinates in two different forms,
// either as a fixed array or as a uti1DArrayListCoord.
//
// The first form is optimal for orphan meshes, whereas
// the second form is optimal for native meshes or
// edited orphan meshes.
//
// In the case of edited orphan meshes, the original
// storage will be fixed. Once the mesh is edited (i.e.
// a node is added or removed), the entire fixed array
// will be converted to the mutatable form and the
// original fixed pointer will be de-allocated.
//
// Note that if the coordinates of an existing array item
// are modified in the fixed form then the object
// will not be mutated.
//
// If a fixed array of 2D coordinates is used to
// construct an object, the original 2D fixed array
// will be copied and the original array deleted.
//
//////////////////////////////////////////////////////

#ifndef utiCoordArray3D_h
#define utiCoordArray3D_h

//
// SECTION: System includes
//
#include <assert.h>

//
// Begin local includes
//
#include <climits>
#include <cowListInt.h>
#include <BasicConstants.h>
#include <typTypeTag.h>

#include <cowCOW.h>
#include <utiCoord3D.h>

#include <clsUid.h>
#include <clsIntCOW.h>

//
// SECTION: Forward declarations
//
typedef  float  utiCoordArray2D[2];
typedef  float  utiCoordArray3D[3];

COWLIST_DECL(utiCoord3D, uti1DArrayListCoord);

//
// SECTION: Class definition for uti_CoordCont3D
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class utiCoordCont3D
{
public:
    utiCoordCont3D();

    // The simplest constructor (ok, second simplest).
    //  * If initNumCoord is less than 100, a fixed
    //    length array will be allocated.
    //  * If larger than 100, a mutatable array will
    //    be allocated with the default blocksize.
    // This is done to optimize access for temporary objects
    // in utility methods (e.g. drawing, calculations, etc.)
    utiCoordCont3D( int  initNumCoord );

    //////////////////////////////////////////////////
    // Fixed length constructors.
    // These WILL always adopt the pointer. User should
    // *NOT* delete the memory.

    utiCoordCont3D( float  *adoptMe,
		     int  arrayLength,
		     int  dim = 3 );

    utiCoordCont3D( utiCoordArray3D  *adoptMe,
		     int  arrayLength );

    utiCoordCont3D( utiCoordArray2D  *adoptMe,
		     int  arrayLength );

    //
    ///////////////////////////////////////////////////


    ///////////////////////////////////////////////////
    // Mutatable constructors

    utiCoordCont3D( const uti1DArrayListCoord  &coord );

    // This constructor is intended for advanced users and
    // should only be used if you have a specific reason
    // for specifying the blocksize.
    utiCoordCont3D( uint  initNumCoord,
		     uint  initBlockSize );

    //
    ///////////////////////////////////////////////////


    ///////////////////////////////////////////////////
    // Misc. constructors and destructor

    utiCoordCont3D( const utiCoordCont3D  &copy );
    virtual ~utiCoordCont3D();

    //
    ///////////////////////////////////////////////////


    ////////////////////////////////////////////////
    // Mutator methods. If current storage is fixed,
    // the data will be converted to mutated.
    // All data will be copied. User is responsible
    // for deleting the original memory.

    void  Append( float  x, float  y, float  z );
    void  Append( float  x, float  y );
    void  Append( const float  *realArray,
		  int  arrayLength,
		  int  dim = 3 );
    void  Append( const utiCoord3D  &coord );
    void  Append( const utiCoordArray3D  *coordArray3D,
		  int  arrayLength );
    void  Append( const utiCoordArray2D  *coordArray2D,
		  int  arrayLength );
    void  Append( const uti1DArrayListCoord  &coordList );
    void  Append( const utiCoordCont3D  &coord );

    bool  Remove( int  index );
    bool  Remove( const int  *indexList,
		  int  arrayLength );
    bool  Remove( const cowListInt& indexList );

    //
    ///////////////////////////////////////////////////////


    ///////////////////////////////////////////////////////
    // Modify methods. These will not mutate a fixed array.

    bool  SetCoord( int  index,
		    float   x, float  y, float  z = 0.0 );
    bool  SetCoord( int  index,
		    const utiCoordArray3D  &coord );
    bool  SetCoord( int  index,
		    const utiCoordArray2D  &coord );
    bool  SetCoord( int  index,
		    const utiCoord3D  &coord );

    // Replace the fixed array. Memopry is handed over to uti_CoordCont3D
    
    void SetCArray(float  *adoptMe,
		   int  arrayLength,
		   int  dim = 3);

    //
    ///////////////////////////////////////////////////////


    ///////////////////////////////////////////////////////
    // Query methods.

    inline int  Dim() const { return  3; }
    inline int  NumCoord() const { return  numCoord; }
    inline bool   IsEmpty() const { return  (numCoord == 0); }

    // Returns false if index is out of range
    bool AreCoordsEqual( int  index1,
			 int  index2,
			 float  tolerance ) const;

    bool  operator==( const utiCoordCont3D  &rhs ) const;
    bool  operator!=( const utiCoordCont3D  &rhs ) const;

    //
    ///////////////////////////////////////////////////////


    ///////////////////////////////////////////////////////
    // Accessor methods.
    utiCoord3D  operator[](int index) const;

    bool GetCoord( int  index,  // index = 0,1,..,N-1
		   float  &x,
		   float  &y,
		   float  &z) const;
    bool GetCoord( int  index,  // index = 0,1,..,N-1
		   float  &x,
		   float  &y) const;

    // Return the arraylist as a native C array.
    //
    // WARNING: This is a pointer to the raw storage. If the
    //          coords are currently stored in the mutated
    //          form, they will be unmutated and stored in a
    //          fixed array.
    const float* GetCArray() const;

    //
    ///////////////////////////////////////////////////////


    ///////////////////////////////////////////////////////
    // Misc methods

    utiCoordCont3D&  operator=(const utiCoordCont3D  &rhs);

    void  ClearAll();

    bool  Grow( int  newSize );

    //
///////////////////////////////////////////////////////

///////////////////////////////////////////////////////
// Messaging interface
//


    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;

    //
///////////////////////////////////////////////////////
public: // Database interface
    utiCoordCont3D(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

protected:

    ///////////////////////////////////////////////////////
    // Common members

    int  numCoord;

    // Used in operator[]
    utiCoord3D  dummy;
    int  prevGetIndex;

    //
    ///////////////////////////////////////////////////////

    
    ///////////////////////////////////////////////////////
    // Fixed members & methods

    float* fixedCoord;
    int fixedLength;

    // Converts fixed coord to mutCoord and calls CleanupFixedCoord.
    void MutateFixedCoord();

    // Converts mutated coord to fixed coord.
    void Unmutate();

    // Cleans up fixed coord.
    void  CleanupFixedCoord();

    // Copies 2d fixed coordinate arrays into 3d form and
    // deletes the adoptMe pointer.
    void  Adopt2DFixedCoord( float  *adoptMe,
			     int  arrayLength );

    // Copies 3d fixed coordinate array. Does not delete
    // the pointer. This is used in the copy constructor
    // and the assignment operator. 
    void  Copy3DFixedCoord( float  *copyMe,
			    int  arrayLength );

    //
    ///////////////////////////////////////////////////////


    ///////////////////////////////////////////////////////
    // Mutatable members

    uti1DArrayListCoord  mutCoord;

private:
    clsUid m_ClsUid;
    clsUid m_TempCoordClsUid;
};

COWCOW_DECL(utiCoordCont3D);

//
// SECTION: Stream operators
//



//
// SECTION: Inlines
//

inline
utiCoordCont3D::utiCoordCont3D()
    : numCoord(0),
      dummy(),
      prevGetIndex(INT_MAX),
      fixedCoord(0),
      fixedLength(0),
      mutCoord()
{}

inline
utiCoordCont3D::utiCoordCont3D(
    int  initNumCoord
)
    : numCoord(0),
      dummy(),
      prevGetIndex(INT_MAX),
      fixedCoord(0),
      fixedLength(0),
      mutCoord()
{
    Grow(initNumCoord);
}

inline
utiCoordCont3D::utiCoordCont3D(
    utiCoordArray3D  *adoptMe,
    int  arrayLen
)
    : numCoord(arrayLen/3),
      dummy(),
      prevGetIndex(INT_MAX),
      fixedCoord(0),//adoptMe), compiler error
      fixedLength(arrayLen),
      mutCoord()
{
    assert(0);
}

inline
utiCoordCont3D::utiCoordCont3D(const uti1DArrayListCoord& coord)
    : numCoord(coord.Length()),
      dummy(),
      prevGetIndex(INT_MAX),
      fixedCoord(0),
      fixedLength(0),
      mutCoord(coord)
{

}

inline
utiCoordCont3D::utiCoordCont3D(
    uint  initNumCoord,
    uint  initBlockSize
)
    : numCoord(0),
      dummy(),
      prevGetIndex(INT_MAX),
      fixedCoord(0),
      fixedLength(0), 
      mutCoord(cowEstimateLength, initNumCoord* initBlockSize)
{}
#endif  // #ifdef uti_CoordCont3D_h
