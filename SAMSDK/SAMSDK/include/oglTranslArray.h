#ifndef oglTranslArray_h
#define oglTranslArray_h

#include <gdrRenderer.h>

class oglTranslArray
{
public:
	oglTranslArray();
	~oglTranslArray();

public:
	void Reset();
	void AddVertex(const g3dPoint&, const g3dVector&, const g3dColor&);

public:

	g3dPrimitiveEnum m_ePrim; // 0, 0
	int m_nCount; // 4, 1
	gdrDLId m_DLId; // 8, 2; 12, 3; 16, 4; 24, 3
	int m_nActiveClipPlanes; // 32, 8
	bool m_bFrontCCW; // 36
	bool m_bShadeModel; // 37
	bool m_bCullBF; // 38
	unsigned int m_eDistinguishBF; // 40, 10
	int m_nActiveTexture; // 44, 11
	g3dColor m_defColor; // 48, 12; 52, 13; 56, 14; 60, 15
	float m_afColorBF[4]; // 64, 16; 68, 17; 72, 18; 76, 19
	g3dVector m_defNormal; // 80, 20; 84, 21; 88, 22

	double m_xformTrans[16]; // 96, 12

	float m_fTexcoordX0; // 224, 56
	float m_fTexcoordX1; // 228, 57
	int m_nVertexNumComp; // 232, 58
	gdrGLDataEnum m_eVertexDataType; // 236, 59 
	float* m_points; // 240, 30
	gdrGLDataEnum m_eNormalDataType; // 248, 62
	float* m_normals; // 256, 32
	int m_nColorNumComp; // 264, 66
	gdrGLDataEnum m_eColorDataType; // 268, 67
	float* m_colors; // 272, 34
	int m_nTexCoordNumComp; // 280, 70
	gdrGLDataEnum m_eTexCoordDataType; // 284, 71
	float* m_textureCoords; // 288, 36
};

#endif