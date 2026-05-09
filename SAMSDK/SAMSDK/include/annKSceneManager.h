/* -*- mode: c++ -*- */
#ifndef annKSceneManager_h
#define annKSceneManager_h


// Begin local includes

#include <smgSceneManager.h>
#include <cowMap.h>

//
// Forward declarations
//

class smgScene;
class annKScene;

typedef annKScene* annKSceneP;
COWMAP_ITER_DECL(int, annKSceneP, annKMapInt2Scene);

//
// Class definition
//
class annKSceneManager : public smgSceneManager
{
public:

    ~annKSceneManager();

protected:

    smgScene* AllocScene(int vp);
    smgScene* AllocScene(int vpId, const QString& layerName);

    void FreeScene(int vp);

private:

    annKMapInt2Scene m_scenes;
};

#endif  // #ifdef annKSceneManager_h