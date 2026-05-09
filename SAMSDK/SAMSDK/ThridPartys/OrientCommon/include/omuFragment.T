#ifndef omuFragment_T
#define omuFragment_T

#include <omuFragment.h>

template <class InterfaceObj>
omuFragment<InterfaceObj>::~omuFragment()
{

}

template <class InterfaceObj>
omuFragment<InterfaceObj>::omuFragment(const omuShortcut& sc)
	: omuInterfaceObj(sc)
{
	omuExtendableIntObj<InterfaceObj>::RegisterFragment(this);
}

template <class InterfaceObj>
omuFragment<InterfaceObj>::omuFragment()
	: omuInterfaceObj()
{
	omuExtendableIntObj<InterfaceObj>::RegisterFragment(this);
}

#endif