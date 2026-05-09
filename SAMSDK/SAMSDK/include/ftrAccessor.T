#ifndef ftrAccessor_T
#define ftrAccessor_T

#include <ftrAccessor.h>
#include <ftrFeatureList.h>
#include <ftrFeature.h>
//get number of that type
template <class T>
int ftrAccessor<T>::GetNumber(const ftrFeatureList& fl, bool activeOnly, bool includeExcluded)
{
	return GetIds(fl, activeOnly, includeExcluded).Length();
}

// active means not failed, not suppressed
template <class T>
int ftrAccessor<T>::GetNumberActive(const ftrFeatureList& fl)
{
	return GetIds(fl, true, true).Length();
}

//get ids
template <class T>
cowListInt ftrAccessor<T>::GetActiveIds(const ftrFeatureList& fl)
{
	return GetIds(fl, true, true);
}

// get names
template <class T>
cowListString ftrAccessor<T>::GetActiveNames(const ftrFeatureList& fl)
{
	return GetNames(fl, true, true);
}

template <class T>
cowListInt ftrAccessor<T>::GetActiveIdsForSimulation(const ftrFeatureList& fl)
{
	return GetIds(fl, true, false);
}

template <class T>
cowListString ftrAccessor<T>::GetActiveNamesForSimulation(const ftrFeatureList& fl)
{
	return GetNames(fl, true, false);
}

#endif