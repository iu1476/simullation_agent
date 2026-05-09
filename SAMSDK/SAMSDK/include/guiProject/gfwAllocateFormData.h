/* -*- mode: c++ -*- */

// Begin local includes
#include <gfwManagerForm.h>

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0)
{
    gfwColumnData arr_s[] = { d0 };
    return gfwColumnData::allocate(arr_s, 1);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1)
{
    gfwColumnData arr_s[] = { d0, d1 };
    return gfwColumnData::allocate(arr_s, 2);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2)
{
    gfwColumnData arr_s[] = { d0, d1, d2 };
    return gfwColumnData::allocate(arr_s, 3);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3 };
    return gfwColumnData::allocate(arr_s, 4);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4 };
    return gfwColumnData::allocate(arr_s, 5);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5 };
    return gfwColumnData::allocate(arr_s, 6);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6 };
    return gfwColumnData::allocate(arr_s, 7);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7 };
    return gfwColumnData::allocate(arr_s, 8);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8 };
    return gfwColumnData::allocate(arr_s, 9);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8,
                         const gfwColumnData& d9)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9 };
    return gfwColumnData::allocate(arr_s, 10);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8,
                         const gfwColumnData& d9,
                         const gfwColumnData& dA)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA };
    return gfwColumnData::allocate(arr_s, 11);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8,
                         const gfwColumnData& d9,
                         const gfwColumnData& dA,
                         const gfwColumnData& dB)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB };
    return gfwColumnData::allocate(arr_s, 12);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8,
                         const gfwColumnData& d9,
                         const gfwColumnData& dA,
                         const gfwColumnData& dB,
                         const gfwColumnData& dC)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC };
    return gfwColumnData::allocate(arr_s, 13);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8,
                         const gfwColumnData& d9,
                         const gfwColumnData& dA,
                         const gfwColumnData& dB,
                         const gfwColumnData& dC,
                         const gfwColumnData& dD)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC, dD };
    return gfwColumnData::allocate(arr_s, 14);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8,
                         const gfwColumnData& d9,
                         const gfwColumnData& dA,
                         const gfwColumnData& dB,
                         const gfwColumnData& dC,
                         const gfwColumnData& dD,
                         const gfwColumnData& dE)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC, dD, dE };
    return gfwColumnData::allocate(arr_s, 15);
}

inline const gfwColumnData*
gfwAllocateColumnData(const gfwColumnData& d0,
                         const gfwColumnData& d1,
                         const gfwColumnData& d2,
                         const gfwColumnData& d3,
                         const gfwColumnData& d4,
                         const gfwColumnData& d5,
                         const gfwColumnData& d6,
                         const gfwColumnData& d7,
                         const gfwColumnData& d8,
                         const gfwColumnData& d9,
                         const gfwColumnData& dA,
                         const gfwColumnData& dB,
                         const gfwColumnData& dC,
                         const gfwColumnData& dD,
                         const gfwColumnData& dE,
                         const gfwColumnData& dF)
{
    gfwColumnData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC, dD, dE, dF };
    return gfwColumnData::allocate(arr_s, 16);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0)
{
    gfwFunctionData arr_s[] = { d0 };
    return gfwFunctionData::allocate(arr_s, 1);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1)
{
    gfwFunctionData arr_s[] = { d0, d1 };
    return gfwFunctionData::allocate(arr_s, 2);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2)
{
    gfwFunctionData arr_s[] = { d0, d1, d2 };
    return gfwFunctionData::allocate(arr_s, 3);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3 };
    return gfwFunctionData::allocate(arr_s, 4);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4 };
    return gfwFunctionData::allocate(arr_s, 5);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5 };
    return gfwFunctionData::allocate(arr_s, 6);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6 };
    return gfwFunctionData::allocate(arr_s, 7);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7 };
    return gfwFunctionData::allocate(arr_s, 8);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8 };
    return gfwFunctionData::allocate(arr_s, 9);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8,
                         const gfwFunctionData& d9)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9 };
    return gfwFunctionData::allocate(arr_s, 10);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8,
                         const gfwFunctionData& d9,
                         const gfwFunctionData& dA)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA };
    return gfwFunctionData::allocate(arr_s, 11);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8,
                         const gfwFunctionData& d9,
                         const gfwFunctionData& dA,
                         const gfwFunctionData& dB)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB };
    return gfwFunctionData::allocate(arr_s, 12);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8,
                         const gfwFunctionData& d9,
                         const gfwFunctionData& dA,
                         const gfwFunctionData& dB,
                         const gfwFunctionData& dC)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC };
    return gfwFunctionData::allocate(arr_s, 13);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8,
                         const gfwFunctionData& d9,
                         const gfwFunctionData& dA,
                         const gfwFunctionData& dB,
                         const gfwFunctionData& dC,
                         const gfwFunctionData& dD)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC, dD };
    return gfwFunctionData::allocate(arr_s, 14);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8,
                         const gfwFunctionData& d9,
                         const gfwFunctionData& dA,
                         const gfwFunctionData& dB,
                         const gfwFunctionData& dC,
                         const gfwFunctionData& dD,
                         const gfwFunctionData& dE)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC, dD, dE };
    return gfwFunctionData::allocate(arr_s, 15);
}

inline const gfwFunctionData*
gfwAllocateFunctionData(const gfwFunctionData& d0,
                         const gfwFunctionData& d1,
                         const gfwFunctionData& d2,
                         const gfwFunctionData& d3,
                         const gfwFunctionData& d4,
                         const gfwFunctionData& d5,
                         const gfwFunctionData& d6,
                         const gfwFunctionData& d7,
                         const gfwFunctionData& d8,
                         const gfwFunctionData& d9,
                         const gfwFunctionData& dA,
                         const gfwFunctionData& dB,
                         const gfwFunctionData& dC,
                         const gfwFunctionData& dD,
                         const gfwFunctionData& dE,
                         const gfwFunctionData& dF)
{
    gfwFunctionData arr_s[] = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, dA, dB, dC, dD, dE, dF };
    return gfwFunctionData::allocate(arr_s, 16);
}
