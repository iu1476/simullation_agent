#ifndef cowArrayCOW_T
#define cowArrayCOW_T

#include <cowArrayCOW.h>

template <class T, class Dup> 
cowArrayCOW<T, Dup>::cowArrayCOW()
	: cowCOW<T, Dup>(0)
{

}

template <class T, class Dup> 
cowArrayCOW<T, Dup>::~cowArrayCOW()
{

}

#include <cowCOW.T>

#endif