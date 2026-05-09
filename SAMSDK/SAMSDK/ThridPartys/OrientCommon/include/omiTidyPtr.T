#include <omiTidyPtr.h>
#include <malloc.h>

template <typename T>
void omiTidyPtrObjectOutline<T>::Delete(T* p)
{
	if (p)
		delete p;
}


template <typename T>
void omiTidyPtrArrayOutline<T>::Delete(T* p)
{
	if (p)
	{
		delete[] p;
	}
}

void omiTidyPtrFreeOutline::Delete(void* p)
{
	free(p);
}