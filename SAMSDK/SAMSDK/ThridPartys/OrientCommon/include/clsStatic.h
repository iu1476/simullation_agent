#ifndef clsStatic_h
#define clsStatic_h

// Begin local includes
#include <clsIntCOW.h>
#include <clsUid.h>
#include <thrThreadSingleton.h>
// End local includes

class clsStatic : public thrThreadSingleton<clsStatic>
{
	friend class thrThreadSingleton<clsStatic>;
	friend class thrThrSingletonRegistry;

public:
	~clsStatic();

	const clsIntCOW* ConstIntCOW(void);

	const clsUid& ConstUid();

	static int Finalize();

private:
	clsStatic();

	const clsIntCOW* m_IntCOW;

	clsUid m_Uid;
};

#endif