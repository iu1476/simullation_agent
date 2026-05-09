#ifndef clsExtQuant_h
#define clsExtQuant_h

// begin local includes
#include <cowBtreeStringInt.h>
#include <thrThreadSingleton.h>
// end local includes

class clsExtQuant : public thrThreadSingleton<clsExtQuant>
{
	friend class thrThreadSingleton<clsExtQuant>;
	friend class thrThrSingletonRegistry;

public:
	~clsExtQuant();

	int ExtentQuantum(const QString& name, int def);

	int ExtentQuantumConstTiny();
	int ExtentQuantumConstSmall();
	int ExtentQuantumConstMedium();
	int ExtentQuantumConstLarge();
	int ExtentQuantumConstHuge();

	static int Finalize();

private:
	clsExtQuant();

	int m_MasterSwitch;

	cowBtreeStringInt m_LoadedValues;
};

#endif