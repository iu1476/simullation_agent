#ifndef visKContourGnwNodes_h
#define visKContourGnwNodes_h

#include <gdrTypes.h>
#include <odpCEnums.h>

#include <gnwSubdivideNode.h>
#include <gnwSplitNode.h>
#include <gnwRemapNode.h>
#include <gnwDataMapper.h>
#include <gnwContourNode.h>
#include <gnwGraphicsNode.h>
#include <gnwCheckNode.h>
#include <gnwGround.h>

class odpCCommonCTX;
class odpCContourCTX;
class visCContourCTX;
class bmgContourColor;
class visKSceneState;

class visKContourGnwNodes
{
public:
	visKContourGnwNodes(gdrRenderer&);
	~visKContourGnwNodes();

public:
	gnwNode* GetRootNode() { return m_rootNode; }

public:
	void Init(
		gdrRenderer&,
		const odpCCommonCTX&,
		const odpCContourCTX&,
		const visCContourCTX&,
		const visKSceneState*,
		const bmgContourColor*,
		bool,
		float,
		odpCShpRefinementLevelEnm,
		bool,
		gdrGLTextureDimEnum,
		const g3dColor*
	);

	void Deinit(
		gdrRenderer&,
		const odpCContourCTX&
	);

private:
	gnwNode* m_rootNode; // 0, 0
	gnwSubdivideNode m_renderNode; // 8, 1
	gnwSubdivideNode m_passThruNode; // 8448, 1056 

	gnwDataMapper m_dataMapper; // 17024, 2128
	gnwDataMapper::Filter m_filter; // 21792, 2724
	gnwContourNode m_contourNode; // 21928, 2741
	gnwGraphicsNode m_graphicsNode; // 44200, 5525
	gnwPinSet m_pinset; // 44224, 5528
	gnwCheckNode m_checkNode; // 44448, 5556
	gnwGround m_ground; // 53544, 6943
	bool m_useContourLine; // 53552
	bool m_useDiscreteContourEdge; // 53553
	bool m_isInsignificant; // 53554
	bool m_useTexture; // 53555
	g3dColor m_uniformColor; // 53556, 13389; 53560, 13390; 53564, 13391; 53568, 13392
	int m_numInterval; // 53572, 13393
	gdrGLTextureDimEnum m_textureDim; // 53576, 13394
	g3dLineStyleEnum m_lineStyle; // 53580, 13395
	float m_lineSize; // 53584, 13396
};


#endif // !visKContourGnwNodes_h
