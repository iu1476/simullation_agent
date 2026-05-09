#ifndef cow2DArray_T
#define cow2DArray_T

#include <cow2DArray.h>
#include <cstring>

template <class Type>
cow2DArrayRep<Type>::cow2DArrayRep(int r, int c)
{
	rows = r;
	cols = c;
	if (r && c)
	{
		if (std::is_pod<Type>::value)
		{
			array = (Type*)malloc(sizeof(Type) * rows * cols);
			std::memset(array, 0, sizeof(Type) * rows * cols);
		}
		else
		{
			array = new Type[rows * cols];
		}
	}
	else
	{
		array = 0;
	}
}


template <class Type>
cow2DArrayRep<Type>::cow2DArrayRep(const cow2DArrayRep<Type>& copy)
{
	rows = copy.rows;
	cols = copy.cols;
	if (rows && cols)
	{
		if (std::is_pod<Type>::value)
			array = (Type*)malloc(sizeof(Type) * rows * cols);
		else
			array = new Type[rows * cols];
		std::copy_n(copy.array, rows * cols, array);
	}
	else
	{
		array = 0;
	}
		
}

template <class Type>
cow2DArrayRep<Type>& cow2DArrayRep<Type>::operator=(const cow2DArrayRep<Type>& copy)
{
	if (this != &copy)
	{
		if (std::is_pod<Type>::value)
			free(array);
		else
			delete[] array;

		rows = copy.rows;
		cols = copy.cols;
		if (rows && cols)
		{
			if (std::is_pod<Type>::value)
				array = (Type*)malloc(sizeof(Type) * rows * cols);
			else
				array = new Type[rows * cols];

			std::copy_n(copy.array, rows * cols, array);
		}
		else
		{
			array = 0;
		}
	}

	return *this;
}

template <class Type>
cow2DArrayRep<Type>::~cow2DArrayRep()
{
	if (std::is_pod<Type>::value)
		free(array);
	else
		delete[] array;
}

template <class Type>
cow2DArray<Type>::cow2DArray(int r, int c)
	: rep(new cow2DArrayRep<Type>(r, c))
{
}

template <class Type>
cow2DArray<Type>::cow2DArray(int r, int c, const Type& def)
	: rep(new cow2DArrayRep<Type>(r, c))
{
	for (int i = 0; i < r; ++i)
	{
		for (int j = 0; j < c; ++j)
		{
			rep.Get().array[i * c + j] = def;
		}
	}
}

#endif