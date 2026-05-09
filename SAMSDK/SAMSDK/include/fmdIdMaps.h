/* -*- mode: c++ -*- */
#ifndef fmdIdMaps_h
#define fmdIdMaps_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//



// Begin local includes
#include <qglobal.h>
#include <omiSingleton.h>


#define IDMAP_LIST_START   10
#define IDMAP_LIST_INC     10
//
// Forward declarations
//

class fmdGLImage;
class oglTarget;

//
// Class definition
//


class fmdIdMaps : public omiSingleton<fmdIdMaps>
{
    friend class omiSingleton<fmdIdMaps>;
    fmdIdMaps();

public:

    ~fmdIdMaps();

    void SetImage(fmdGLImage*);
    void MakeCurrent(oglTarget* pTarget, int* pnIdMapID);
    void Format(unsigned int uRedBits = 8,
        unsigned int uGreenBits = 8,
        unsigned int uBlueBits = 8,
        unsigned int uAlphaBits = 8,
        unsigned int uShiftBits = 0);
    uint Query(int nIdMapID, int nX, int nY, int nRange = 0);
    uint Query(int nIdMapID, float fX, float fY, float fRange = 0.f);
    void Release(int* pnIdMapID);

    // Warning!!!  Calling the function will cause the vismap data to be
    //             sorted so future calls to the Query method will have
    //             INVALID results.
    //             When 0 is returned, there are no more IDs.
    // Ex:  uint id;
    //      while( id = GetNextID() )
    //          do_something_( id );
    uint GetNextID(int nIdMapID);

private:

    struct IdMap
    {
        int	    nSize;	    	// Might not be nWidth * nHeight!
        int   	nWidth;
        int   	nHeight;
        uint*   puData;
        int	    nListSize; 	// Size of puList
        int	    nListCount;	// Length of puList (# entries)
                                        // -1 indicates list not computed
        uint* puList;
        uint* puPrevPos;	// Used by GetNextID().  If non-zero,
                                        // calls to Query() are inappropriate!
    };

    fmdGLImage* m_pImage;
    oglTarget* m_pTarget;
    int m_nNumMaps;
    IdMap* m_pMaps;
    IdMap* m_pCurMap;
    int m_nLargestList;

    //////////////////
    // Hidden
    fmdIdMaps(const fmdIdMaps&);
    fmdIdMaps& operator=(const fmdIdMaps&);
    int operator==(const fmdIdMaps&) const;
    int operator!=(const fmdIdMaps&) const;
};


#endif  // #ifdef fmdIdMaps_h