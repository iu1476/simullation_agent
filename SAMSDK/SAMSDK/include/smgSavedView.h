#ifndef smgSavedView_h
#define smgSavedView_h

// Includes

#include <assert.h> 


//
// Begin Local Includes
//

#include <g3dCamera.h>

class smgSavedView
{
public:
    smgSavedView();

    const g3dCamera& GetCamera() const;
    void SetCamera(const g3dCamera&);

    bool GetAutoFitAfterApply() const;
    void SetAutoFitAfterApply(bool bAutoFitFlag);
    // If this flag is true, the code should perform
    // a fit after using this camera; otherwise it should
    // only apply the camera (without performing a fit 
    // afterwards)

    bool IsValid() const;
    void SetValid(bool bValid);

private:
    g3dCamera m_camera;
    // The saved camera
    bool m_bAutoFitAfterApply; // 220, 
    // If true, the code should perform an auto fit after
    // applying the camera to a scene
    bool m_bValid; // 221
    // If false, this view has not yet been defined
    // Although this should be decoupled from this class
    // (it is necessary for managing saved view, not for
    // saving one view) it is here to avoid defining yet 
    // another type that also includes that information.
};


////////////////////////////////////////
// inlines

inline smgSavedView::smgSavedView() :
        m_bAutoFitAfterApply(false),
        m_bValid(false)
{
}


inline const g3dCamera& smgSavedView::GetCamera() const
{
    assert(m_bValid);

    return m_camera;
}


inline void smgSavedView::SetCamera(const g3dCamera& camera)
{
    m_camera = camera;
}


inline bool smgSavedView::GetAutoFitAfterApply() const
{
    assert(m_bValid);

    return m_bAutoFitAfterApply;
}


inline void smgSavedView::SetAutoFitAfterApply(bool bAutoFitFlag)
{
    m_bAutoFitAfterApply = bAutoFitFlag;
}

inline bool smgSavedView::IsValid() const
{
    return m_bValid;
}


inline void smgSavedView::SetValid(bool bValid)
{
    m_bValid = bValid;
}




#endif // #ifndef smgSavedView_h
