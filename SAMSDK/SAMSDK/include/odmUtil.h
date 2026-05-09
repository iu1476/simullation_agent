#ifndef odmUtil_h
#define odmUtil_h

class shpShape;
class odmVariable;

typedef float (*ComplexFunc)(double, float, double, float);

class odmUtil
{
public:
	static int numExtraFaceNodes(const shpShape*);
	static bool isXformRequire(const odmVariable&);
	static void getComplexFunc(const odmVariable&, ComplexFunc* pFunc, double&, double&);
private:
	static bool complexComputation(const odmVariable&);
	static float complexReal(double, float, double, float);
	static float complexImaginary(double, float, double, float);
	static float complexMagnitude(double, float, double, float);
	static float complexPhase(double, float, double, float);
	static float complexAtAngle(double, float, double, float);
};

#endif