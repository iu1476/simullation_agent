#ifndef anmFImage_h
#define anmFImage_h

// begin local includes

class QString;

enum omiImageOptions {
	anmF_IMAGE_HAS_ALPHA = 0x01,
	anmF_IMAGE_OWNS_DATA = 0x02, // If set, data is free'd in destructor
	anmF_IMAGE_PACKED = 0x04, // Image data width is not 4-byte aligned
	anmF_IMAGE_BGR = 0x08, // Image data is in BGR order
	anmF_IMAGE_FLIPPED = 0x10 // Image data rows are bottom-to-top
};

class anmFImage
{
public:
	anmFImage(int w, int h, unsigned char* pData, int eOptions, const QString* psFile = 0);
	virtual ~anmFImage();

	// Accessors

	int getOptions() const { return m_eOptions; }
	unsigned char* getData() const { return m_pData; }
	int getWidth() const { return m_nWidth; }
	int getHeight() const { return m_nHeight; }
	int getDataWidth() const { return m_nDataWidth; }
	// Get pointer into given position of data
	unsigned char* getData(int x, int y) const;

	// Replace the RGB data for the image. If remaining parameters are not
	// passed in, it is assumed the current values should persist.
	void setData(unsigned char* pData, int w = 0, int h = 0, int eOptions = -1);

	// Reverse order of color components: RGB <-> BGR
	void reverseComponents();

	void dropAlpha();

	void flip();

	const QString* getFilename() const { return m_psFilename; }

	static anmFImage* fromFile(const QString& fileName);


private:

	int m_eOptions; // 8, 2 omiImageOptions

	unsigned char* m_pData; // 16, 2 Pixel data
	int m_nDataWidth; // 24, 6 multiple of 4 width of data
	int m_nWidth; // 28, 7 width of data
	int m_nHeight; // 32, 8 height of data

	QString* m_psFilename; // 40, 5 Filename if image loaded from a file

private: // Hidden

	anmFImage(const anmFImage&);
	anmFImage& operator=(const anmFImage&);

};

#endif