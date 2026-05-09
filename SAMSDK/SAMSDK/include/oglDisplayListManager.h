#ifndef oglDisplayListManager_h
#define oglDisplayListManager_h

//
// Includes
//
// 
// Begin local includes
#include <cowList.h>
#include <omiSingleton.h>
#include <gdrRenderer.h>
#include <oglUtils.h>

COWLIST_DECL(gdrDLId, oglDLDataList);

enum OGLDisplayListCacheEnum
{
    OGL_DlCacheNone,
    OGL_DlCacheDefault
};


////////////////////////////////////////////////////////////
// oglDisplayListManager


class oglDisplayListManager : public omiSingleton<oglDisplayListManager>, public gdrDisplayListManager
{
    friend class omiSingleton<oglDisplayListManager>;
    oglDisplayListManager();

public:
    void SetGlxContexts(
        QOpenGLContext*  glxctxOverlay,
        QOpenGLContext*  glxctxDrawBuffer,
        QOpenGLContext*  glxctxPBuffer,
        QSurface* glxdrawOverlay,
        QSurface* glxdrawDrawBuffer,
        QSurface* glxdrawPBuffer,
        bool bOverlayAndDrawShareDL,
        bool bDrawAndPBufferShareDL
    );

    bool AreDisplayListsShared(const QOpenGLContext*  glxctx_A, const QOpenGLContext*  glxctx_B) const;

    void SetActiveCache(OGLDisplayListCacheEnum eCacheId);

    void DetermineContext(bool);

    gdrDLId BeginDL(gdrDLId cId, // 0 for new DL to create, !0 for old DL to replace
        uint uCounter,
        bool bCache);

    bool EndDL();
    bool ExecuteDL(gdrDLId cId, uint uCounter, bool bCached);

    bool CreatingCachedDL() const;

    void DeleteDL(gdrDLId cId);

    // Delete all stored OpenGL display lists and remove them from the map
    void PurgeDisplayLists();

    void DumpCurrentDL();
    // This method will allow the GLX Glyph Server to interrupt an 
    // in-progress DL generation to create DLs for fonts and markers 
    // as needed.

    bool LockDisplayLists();
    // Allows a client to lock display list creation therefore inhibiting
    // display list creation by the manager. 
    // It returns true if the lock was granted, false otherwise (this will 
    // be the case if a display list is already being created)
    void UnlockDisplayLists();
    // Releases a client lock on display list creation
    bool CanLockDisplayLists() const;
    // Returns true if display lists were locked by LockDisplayLists and
    // not yet unlocked by UnlockDisplayLists.

    // AbandonDisplayLists is called to avoid deleting display lists at shutdown.
    // The issue is that the HKSgui process closes shared resources before HKSker
    // gets a chance to cleanly delete the display lists.
    void AbandonDisplayLists();

private:

    bool IsKnownContext(QOpenGLContext* ) const;
    // check if the given context is a known context (i.e.
    // one that participates in the sharing

    QOpenGLContext*   m_glxctxOverlay; // 16, 2
    QOpenGLContext*   m_glxctxDrawBuffer; // 24, 3
    QOpenGLContext*   m_glxctxPBuffer; // 32, 4
    QSurface* m_glxdrawOverlay; // 40, 5
    QSurface* m_glxdrawDrawBuffer; // 48, 6
    QSurface* m_glxdrawPBuffer; // 56, 7
    struct
    {
        unsigned char m_bOverlayAndDrawShareDL : 1;
        unsigned char m_bDrawAndPBufferShareDL : 1;
    } m_sShareContextFlags; // 64

    QOpenGLContext* m_glxctxCurrentDL; // 72, 9
    QOpenGLContext* m_glxctxBeginToEndDL; // 80, 10
    // Current context when BeginDL is called, or NULL
    // after EndDL or DumpCurrentDL are called,
    bool m_bExternalLockDL; // 88
    // true if a client requested, and was granted, a lock
    // on display lists creation
    bool m_bCachedDL; // 89
    bool m_bInterruptedDL; // 90 true between DumpCurrentDL and EndDL

    // This flag is to avoid deleting display lists at shutdown.  The issue
    // is the the HKSgui process closes shared resources before HKSker gets
    // a chance to cleanly delete the display lists.
    bool	m_bAbandonedDLs; // 91 Set true at shutdown.

    OGLDisplayListCacheEnum m_eActiveCache;	// 92, 23 Id of the currently active cache

    oglDLDataList m_listGenericPool; // 96
    oglDLDataList* m_pActiveDlList; // 128, 16 Pointer to the active list; NULL if none
    GLuint	   m_uCurrentDisplayListId; // 136, 34

    QSurface* m_pCurrentSurface; // 144, 18

    static GLuint m_uNextListId;

    // Methods for performing DL operations on a given DL pool.

    void DeleteFromPool(oglDLDataList& listDLData, GLuint uId);
    // Delete the specified display list and remove it from the the 
    // map/list (if it exists)
};


////////////////////////////////////////////////////////////
// inlines

inline bool oglDisplayListManager::CreatingCachedDL() const
{
    return m_glxctxBeginToEndDL != nullptr;
}


inline bool oglDisplayListManager::CanLockDisplayLists() const
{
    return !m_bExternalLockDL && m_glxctxBeginToEndDL == nullptr;
}


inline bool oglDisplayListManager::IsKnownContext(QOpenGLContext*  glxctx) const
{
    return glxctx == m_glxctxOverlay ||
        glxctx == m_glxctxDrawBuffer;
}

#endif	// #ifndef oglDisplayListManager_h
