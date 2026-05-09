#ifndef odmExtrapolateData_h
#define odmExtrapolateData_h

#include <odmVariable.h>

class shpShape;

class odmExtrapolateData
{
	friend class odpKScalarSet;
	friend class odpKTensorSet;

public:
	odmExtrapolateData(const odmVariable&, const shpShape*, bool);
	~odmExtrapolateData();

public:
	void Extrapolate(const float*, float*, int, int, shpExtrapolationMethodEnm = shp_ELEMENT_ORDER);
	void ExtrapolateCaxa(const float*, float*, int, int);
	void ExtrapolateQuat(const float*, float*, int, int);

private:
	int m_stride; // 0, 0
	int m_displayStride; // 4, 1
	resOutputPositionEnm m_outputPos; // 8, 2
	odmPositionEnm m_odmPos; // 12, 3
	odmPositionEnm m_displayOutputPos; // 16, 4
	const shpShape* m_shape; // 24, 3
	float* m_nodeWeights; // 32, 4
	float* m_nodeValues; // 40, 5
	bool m_useOriginData; // 48
	bool m_isCaxaElement; // 49
};

#endif