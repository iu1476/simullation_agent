/* -*- mode: c++ -*- */
#ifndef caxBackPointer_h
#define caxBackPointer_h

// Begin local includes
#include <caxStruct.h>
#include <caxEnum.h>
// End local includes

extern "C"
{
    /// Creates BackPointer
    int caxBackPointer_Create(caxENTITY* entity, ///< entity that will store backpointer
        void* gc,           ///< pointer to gml entity
        void* origGc     ///< original gc pointer
    );

    /// Returns pointer to GC corresponding to this ACIS entity
    int caxBackPointer_Get(const caxENTITY* pEntity, void** bp);

    /// Returns original pointer to GC corresponding to this ACIS entity
    int caxBackPointer_GetOriginal(const caxENTITY* pEntity, void** bp);

    /// Changes or creates a BPA linking the given ACIS entity w/ the
    /// given GC, and storing the given original GC pointer.
    int caxBackPointer_Change(caxENTITY* pEntity,
        void* pNewGC,  ///< new corr. GC 
        void* pNewOrigGC, ///< new original GC  
        int apiNeeded
    );

    /// Fills an array of pointers to GCs that were all split from the same
   /// GC. The original GC is taken from the given entity.
    int caxBackPointer_GetSplitGCs(caxENTITY* pEntity,
        caxVoidArray* pSplitGCs
    );
}  // end extern C

#endif