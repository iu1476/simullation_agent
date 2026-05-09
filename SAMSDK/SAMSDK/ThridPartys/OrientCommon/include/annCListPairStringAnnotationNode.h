#ifndef annCListPairStringAnnotationNode_h
#define annCListPairStringAnnotationNode_h

#include <annCListPairStringAnnotation.h>

class annCListPairStringAnnotationNode
{
	friend class annCListPairStringAnnotation;

public:
	annCListPairStringAnnotationNode(const annCPairStringAnnotation&, uint);
	~annCListPairStringAnnotationNode();

private:
	uint m_Id; // 0, 0
	annCPairStringAnnotation m_Annotation; // 8, 1
	annCListPairStringAnnotationNode* m_Next; // 40, 5
	annCListPairStringAnnotationNode* m_Previous; // 48, 6
};

#endif