/* -*- mode: c++ -*- */
#ifndef smgDefaultSceneManager_h
#define smgDefaultSceneManager_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <smgSceneManager.h>

//
// Forward declarations
//

class smgScene;

//
// Class definition
//


class smgDefaultSceneManager : public smgSceneManager
{
public:

    smgDefaultSceneManager();
    ~smgDefaultSceneManager();

protected:

    smgScene* AllocScene(int vp);
    void FreeScene(int vp);

    smgScene* AllocScene(int vpId, const QString& layerName);

private:

    smgScene** scene;
    int* viewport;
    int		    maxScenes;
    int             numScenes;

    //////////////////
    // Hidden
    smgDefaultSceneManager(const smgDefaultSceneManager&);
    smgDefaultSceneManager& operator=(const smgDefaultSceneManager&);
    int operator==(const smgDefaultSceneManager&) const;
    int operator!=(const smgDefaultSceneManager&) const;
};

#endif  // #ifdef smgDefaultSceneManager_h