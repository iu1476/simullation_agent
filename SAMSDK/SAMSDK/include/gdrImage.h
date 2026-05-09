#ifndef gdrImage_h
#define gdrImage_h

//
// Includes
//

// begin local includes

#include <anmFImage.h>
#include <QString>


enum gdrImagePlacement
{
    // Controlling options (if not set, placement is specified)
    gdr_IMAGE_USE_FIT     = 0x001,
    gdr_IMAGE_USE_ALIGN   = 0x002,
    gdr_IMAGE_TEXTURE     = 0x004,  // overrides all other options
    gdr_IMAGE_MOVIE       = 0x008,

    // the 'fit' options
    gdr_IMAGE_FIT_WIDTH   = 0x010,
    gdr_IMAGE_FIT_HEIGHT  = 0x020,
    gdr_IMAGE_FIT         = gdr_IMAGE_FIT_WIDTH|gdr_IMAGE_FIT_HEIGHT,

    // the 'alignment' options
    gdr_IMAGE_CENTER_X    = 0x040,
    gdr_IMAGE_CENTER_Y    = 0x080,
    gdr_IMAGE_CENTER      = gdr_IMAGE_CENTER_X|gdr_IMAGE_CENTER_Y,
    gdr_IMAGE_LEFT_X      = 0x100,
    gdr_IMAGE_TOP_Y       = 0x200,
    gdr_IMAGE_RIGHT_X     = 0x400,
    gdr_IMAGE_BOTTOM_Y    = 0x800,
    gdr_IMAGE_ALIGN_MASK  = 0xFC0,

    gdr_IMAGE_DEFAULT     = gdr_IMAGE_USE_FIT | gdr_IMAGE_FIT | gdr_IMAGE_CENTER
};

class gdrImage
{
public:
    gdrImage( anmFImage *, int ePlacement = gdr_IMAGE_DEFAULT, bool bOwn=false );
    gdrImage(const gdrImage&);
    virtual ~gdrImage();

    gdrImage &operator=(gdrImage const &);

    // Verify m_pImage is valid for the current m_sName when
    //     gdr_IMAGE_MOVIE is not set.
    // Should be called before relying on m_pImage pointer!!!
    bool validateImage()     const;

    // Accessors

    anmFImage* getImage()         { return m_pImage; }
    bool ownsImage()         const { return m_bImageIsOwned;}

    int getFlags()           const { return m_ePlacement; }

    int getOptions()         const { return m_pImage ? m_pImage->getOptions() : 0; }

    unsigned char *getData() const { return m_pImage ? m_pImage->getData()    : 0; }

    int getActualWidth ()    const { return m_pImage ? m_pImage->getWidth()   : 0; }
    int getActualHeight()    const { return m_pImage ? m_pImage->getHeight()  : 0; }

    // Get pointer into data where clipped portion of image starts
    unsigned char  *getOrigin() const
			    { return m_pImage ? m_pImage->getData(m_nX, m_nY) : 0; }

    // Retrieve coordinate values on the base image data.
    // These values do not include any scaling.
    int             getX()      const { return m_nX      ; }
    int             getY()      const { return m_nY      ; }
    int             getWidth()  const;
    int             getHeight() const;

    // IMPORTANT: Scale is not valid if the corresponding FIT option is set
    float           getScaleX() const { return m_fScaleX ; }
    float           getScaleY() const { return m_fScaleY ; }

    // This call returns the computed position based on the viewport size
    void getPosition( int nViewportWidth, int nViewportHeight,
		      int    *pPositionX, int     *pPositionY,
		      float     *pScaleX, float      *pScaleY ) const;

    // This call returns the stored position and scale values
    void getPosition( float &fPositionX,  float &fPositionY,
		      float &fScaleX,     float &fScaleY ) const;

    float getTranslucency() const { return m_fTranslucency; }
    int   getTexture()      const { return m_nTextureId; }

    // Controllers

    void setScale( float fScaleX, float fScaleY )
	    { m_fScaleX = fScaleX; m_fScaleY = fScaleY; }

    // Values are pixel coords on the base image (i.e. before scaling)
    void setSource( int nX, int nY, int nW, int nH );

    // Values are pixel coords in the viewport
    void setPosition( float nX, float nY )     { m_fPosX =nX; m_fPosY = nY; }

    // Set placement options (data options are protected).
    void setFlags( int ePlacement )            { m_ePlacement = ePlacement; }

    // Replace the RGB data for the image.
    void setImage(anmFImage *, bool bOwn=false);

    void setTranslucency(float fTranslucency)  { m_fTranslucency = fTranslucency; }

    void setTexture(int nTextureId) const      { m_nTextureId = nTextureId; }

    // Reverse order of color components:  RGB <-> BGR
    void reverseComponents() { if(m_pImage) m_pImage->reverseComponents(); }

    // Flip image top-to-bottom
    void flip()              { if(m_pImage) m_pImage->flip(); }

    // imageOptions interface object storage

    bool getShow()                   const { return m_bShow; }
    const QString *getImageName() const { return &m_sName; }

    void setShow(bool bShow)         { m_bShow = bShow; }
    bool setImageName(const QString &sName);


private:

    mutable anmFImage *m_pImage; // 8, 1
    mutable bool m_bImageIsOwned;  // 16 If true, delete image when done with it

    int m_ePlacement;     // 20, 5 gdrImagePlacement

    // These are coordinate values on the base image data so
    // any scaling is applied AFTER this information is retreived.
    int m_nX; // 24, 6
    int m_nY; // 28, 7
    int m_nWidth; // 32, 8
    int m_nHeight; // 36, 9

    // These values can be overridden by the FIT/CENTER options.
    // They are used to produce output values in viewport pixels
    // For gdr_IMAGE_TEXTURE the values are for the sketch plane.
    float m_fPosX;	// 40, 10 Coordinate value in viewport pixels
    float m_fPosY;	// 44, 11 Coordinate value in viewport pixels
    float m_fScaleX;  // 48, 12 m_nWidth  * m_fScaleX is output width
    float m_fScaleY;  // 52, 13 m_nHeight * m_fScaleY is output height

    float m_fTranslucency; // 56, 14

    // If the iamge is mapped to a texture, this is the ID.  If negative,
    // the image was updated and the texture needs to be deleted.
    mutable int m_nTextureId; // 60, 15

    // These were added for convenience for the imageOptions interface object.
    // They may not be honored at other times (i.e. at display time).
    bool m_bShow; // 64
    QString m_sName; // 72, 9; 80, 10
};

#endif
