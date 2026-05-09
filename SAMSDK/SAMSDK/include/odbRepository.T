/* -*- mode: c++ -*- */
#ifndef odbRepository_T
#define odbRepository_T

#include <odbRepository.h>

template <class KEY, class VALUE>
bool odbRepository<KEY, VALUE>::CheckKey(const KEY& name) const
{
	if (IsMember(name))
		return true;

	// todo, throw

	return true;
}

#include <cowBtree.T>

#endif // #ifndef odbRepository_T