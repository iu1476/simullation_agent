#ifndef omiSwapper_h
#define omiSwapper_h

// Begin local includes
#include <qglobal.h>
// End local includes

#define OMI_SWAPPER_LITTLE_ENDIAN_TYPE 0
#define OMI_SWAPPER_BIG_ENDIAN_TYPE 1

#define OMI_SWAPPER_SWAP_REQUIRED(X) ((X)!=OMI_SWAPPER_LITTLE_ENDIAN_TYPE)
// **********************************************************************

class omiSwapperGuts
{
public:
    static inline void SwapIn(char const* xp, ushort& i)
    {
        ushort x = *reinterpret_cast<ushort const*>(xp);
        i = (x << 8 & 0xFF00) |
            (x >> 8 & 0x00FF);
    };

    static inline void SwapOut(char* xp, ushort const& i)
    {
        *reinterpret_cast<ushort*>(xp) =
            (i << 8 & 0xFF00) |
            (i >> 8 & 0x00FF);
    };

    static inline void SwapIn(char const* xp, uint& i)
    {
        uint x = *reinterpret_cast<uint const*>(xp);
        i = (x << 24 & 0xFF000000) |
            (x << 8 & 0x00FF0000) |
            (x >> 8 & 0x0000FF00) |
            (x >> 24 & 0x000000FF);
    };

    static inline void SwapOut(char* xp, uint const& i)
    {
        *reinterpret_cast<uint*>(xp) =
            (i << 24 & 0xFF000000) |
            (i << 8 & 0x00FF0000) |
            (i >> 8 & 0x0000FF00) |
            (i >> 24 & 0x000000FF);
    };

    static inline void SwapIn(char const* xp, quint64& i)
    {
#if OMI_SWAPPER_SWAP_REQUIRED(OMI_SWAPPER_LITTLE_ENDIAN_TYPE)
        quint64 x1 = *reinterpret_cast<uint const*>(xp);
        quint64 x0 = *reinterpret_cast<uint const*>(xp + 4);
#else
        quint64 x0 = *reinterpret_cast<uint const*>(xp);
        quint64 x1 = *reinterpret_cast<uint const*>(xp + 4);
#endif
        i =
            (x0 << 56 & 0xFF00000000000000U) |
            (x0 << 40 & 0x00FF000000000000U) |
            (x0 << 24 & 0x0000FF0000000000U) |
            (x0 << 8 & 0x000000FF00000000U) |
            (x1 << 24 & 0x00000000FF000000U) |
            (x1 << 8 & 0x0000000000FF0000U) |
            (x1 >> 8 & 0x000000000000FF00U) |
            (x1 >> 24 & 0x00000000000000FFU);
    };

    static inline void SwapOut(char* xp, quint64 const& i)
    {
#if OMI_SWAPPER_SWAP_REQUIRED(OMI_SWAPPER_LITTLE_ENDIAN_TYPE)
        * reinterpret_cast<uint*>(xp) =
            (i << 24 & 0xFF000000) |
            (i << 8 & 0x00FF0000) |
            (i >> 8 & 0x0000FF00) |
            (i >> 24 & 0x000000FF);
        *reinterpret_cast<uint*>(xp + 4) =
            (i >> 8 & 0xFF000000) |
            (i >> 24 & 0x00FF0000) |
            (i >> 40 & 0x0000FF00) |
            (i >> 56 & 0x000000FF);
#else
        * reinterpret_cast<uint*>(xp) =
            (i >> 8 & 0xFF000000) |
            (i >> 24 & 0x00FF0000) |
            (i >> 40 & 0x0000FF00) |
            (i >> 56 & 0x000000FF);
        *reinterpret_cast<uint*>(xp + 4) =
            (i << 24 & 0xFF000000) |
            (i << 8 & 0x00FF0000) |
            (i >> 8 & 0x0000FF00) |
            (i >> 24 & 0x000000FF);
#endif
    };

    static void ExternalizeArray(char* xp, ushort const* ip, int count);
    static void InternalizeArray(char const* xp, ushort* ip, int count);

    static void ExternalizeArray(char* xp, uint const* ip, int count);
    static void InternalizeArray(char const* xp, uint* ip, int count);

    static void ExternalizeArray(char* xp, quint64 const* ip, int count);
    static void InternalizeArray(char const* xp, quint64* ip, int count);

    static void CopyBytes(void* dst, void const* src, int len);
};

// *************************************************************************************

template <int S>
class omiSwapperTraits;

template <>
class omiSwapperTraits<2>
{
public:
    typedef ushort SwapType;

    enum { ExternalSize = 2 };

    static inline void SwapIn(char const* xp, ushort& i) { omiSwapperGuts::SwapIn(xp, i); };
    static inline void SwapOut(char* xp, ushort const& i) { omiSwapperGuts::SwapOut(xp, i); };

    static inline void CopyIn(char const* xp, ushort& i) { i = *reinterpret_cast<ushort const*>(xp); };
    static inline void CopyOut(char* xp, ushort const& i) { *reinterpret_cast<ushort*>(xp) = i; };

    static inline void ExternalizeArray(char* xp, ushort const* ip, int count) { omiSwapperGuts::ExternalizeArray(xp, ip, count); };
    static inline void InternalizeArray(char const* xp, ushort* ip, int count) { omiSwapperGuts::InternalizeArray(xp, ip, count); };
};

template <> class omiSwapperTraits<4>
{
public:
    typedef uint SwapType;

    enum { ExternalSize = 4 };

    static inline void SwapIn(char const* xp, uint& i) { omiSwapperGuts::SwapIn(xp, i); };
    static inline void SwapOut(char* xp, uint const& i) { omiSwapperGuts::SwapOut(xp, i); };

    static inline void CopyIn(char const* xp, uint& i) { i = *reinterpret_cast<uint const*>(xp); };
    static inline void CopyOut(char* xp, uint const& i) { *reinterpret_cast<uint*>(xp) = i; };

    static inline void ExternalizeArray(char* xp, uint const* ip, int count) { omiSwapperGuts::ExternalizeArray(xp, ip, count); };
    static inline void InternalizeArray(char const* xp, uint* ip, int count) { omiSwapperGuts::InternalizeArray(xp, ip, count); };
};

template <>
class omiSwapperTraits<8>
{
public:
    typedef quint64 SwapType;

    enum { ExternalSize = 8 };

    static inline void SwapIn(char const* xp, quint64& i) { omiSwapperGuts::SwapIn(xp, i); };
    static inline void SwapOut(char* xp, quint64 const& i) { omiSwapperGuts::SwapOut(xp, i); };

    static inline void CopyIn(char const* xp, quint64& i)
    {
#if OMI_SWAPPER_SWAP_REQUIRED(OMI_SWAPPER_LITTLE_ENDIAN_TYPE)
        quint64 x = *reinterpret_cast<uint const*>(xp);
        i = (x << 32) | *reinterpret_cast<uint const*>(xp + 4);
#else
        quint64 x = *reinterpret_cast<uint const*>(xp + 4);
        i = (x << 32) | *reinterpret_cast<uint const*>(xp);
#endif
    };

    static inline void CopyOut(char* xp, quint64 const& i)
    {
#if OMI_SWAPPER_SWAP_REQUIRED(OMI_SWAPPER_LITTLE_ENDIAN_TYPE)
        * reinterpret_cast<uint*>(xp) = (i >> 32) & 0xFFFFFFFF;
        *reinterpret_cast<uint*>(xp + 4) = i & 0xFFFFFFFF;
#else
        * reinterpret_cast<uint*>(xp) = i & 0xFFFFFFFF;
        *reinterpret_cast<uint*>(xp + 4) = (i >> 32) & 0xFFFFFFFF;
#endif
    };

    static inline void ExternalizeArray(char* xp, quint64 const* ip, int count) { omiSwapperGuts::ExternalizeArray(xp, ip, count); };
    static inline void InternalizeArray(char const* xp, quint64* ip, int count) { omiSwapperGuts::InternalizeArray(xp, ip, count); };
};

// *************************************************************************************

class omiSwapper
{
public:
    enum EndianType {
        LittleEndianType = OMI_SWAPPER_LITTLE_ENDIAN_TYPE,
        BigEndianType = OMI_SWAPPER_BIG_ENDIAN_TYPE
    };

    omiSwapper(EndianType ty);

    inline bool SwapRequired() const { return m_SwapRequired; };

    // *************************************************************************************

    template <typename T>
    inline int ExternalizeScalar(char* xp, T const& data) const
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        if (SwapRequired())
            omiSwapperTraits<sizeof(T)>::SwapOut(xp, reinterpret_cast<SwapType const&>(data));
        else
            omiSwapperTraits<sizeof(T)>::CopyOut(xp, reinterpret_cast<SwapType const&>(data));

        return omiSwapperTraits<sizeof(T)>::ExternalSize;
    }

    template <typename T>
    inline int ExternalizeArray(char* xp, T const* datap, int count) const
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        if (SwapRequired())
            omiSwapperTraits<sizeof(T)>::ExternalizeArray(xp, reinterpret_cast<SwapType const*>(datap), count);
        else if (reinterpret_cast<void*>(xp) != reinterpret_cast<void const*>(datap))
            omiSwapperGuts::CopyBytes(xp, datap, count * sizeof(T));

        return omiSwapperTraits<sizeof(T)>::ExternalSize * count;
    }

    // *************************************************************************************

    template <typename T>
    inline int InternalizeScalar(char const* xp, T& data) const
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        if (SwapRequired())
            omiSwapperTraits<sizeof(T)>::SwapIn(xp, reinterpret_cast<SwapType&>(data));
        else
            omiSwapperTraits<sizeof(T)>::CopyIn(xp, reinterpret_cast<SwapType&>(data));

        return omiSwapperTraits<sizeof(T)>::ExternalSize;
    }

    template <typename T>
    inline int InternalizeArray(char const* xp, T* datap, int count) const
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        if (SwapRequired())
            omiSwapperTraits<sizeof(T)>::InternalizeArray(xp, reinterpret_cast<SwapType*>(datap), count);
        else if (reinterpret_cast<void const*>(xp) != reinterpret_cast<void*>(datap))
            omiSwapperGuts::CopyBytes(datap, xp, count * sizeof(T));

        return omiSwapperTraits<sizeof(T)>::ExternalSize * count;
    }

    // *************************************************************************************

    template <typename T>
    inline static int ExternalSize(T const& data = 0)
    {
        return omiSwapperTraits<sizeof(T)>::ExternalSize;
    }

private:
    bool m_SwapRequired;
};

// *************************************************************************************

template <bool S> class omiSwapperFixedPolicy
{
};

template <> class omiSwapperFixedPolicy<false>
{
public:
    template <typename T>
    static inline void ExternalizeScalar(char* xp, T const& data)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperTraits<sizeof(T)>::CopyOut(xp, reinterpret_cast<SwapType const&>(data));
    }

    template <typename T>
    static inline void ExternalizeArray(char* xp, T const* datap, int count)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperGuts::CopyBytes(xp, datap, count * sizeof(T));
    }

    template <typename T>
    static inline void InternalizeScalar(char const* xp, T& data)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperTraits<sizeof(T)>::CopyIn(xp, reinterpret_cast<SwapType&>(data));
    }

    template <typename T>
    static inline void InternalizeArray(char const* xp, T* datap, int count)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperGuts::CopyBytes(datap, xp, count * sizeof(T));
    }
};

template <> class omiSwapperFixedPolicy<true>
{
public:
    template <typename T>
    static inline void ExternalizeScalar(char* xp, T const& data)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperTraits<sizeof(T)>::SwapOut(xp, reinterpret_cast<SwapType const&>(data));
    }

    template <typename T>
    static inline void ExternalizeArray(char* xp, T const* datap, int count)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperTraits<sizeof(T)>::ExternalizeArray(xp, reinterpret_cast<SwapType const*>(datap), count);
    }

    template <typename T>
    static inline void InternalizeScalar(char const* xp, T& data)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperTraits<sizeof(T)>::SwapIn(xp, reinterpret_cast<SwapType&>(data));
    }

    template <typename T>
    static inline void InternalizeArray(char const* xp, T* datap, int count)
    {
        typedef typename omiSwapperTraits<sizeof(T)>::SwapType SwapType;
        omiSwapperTraits<sizeof(T)>::InternalizeArray(xp, reinterpret_cast<SwapType*>(datap), count);
    }
};

// *************************************************************************************

class omiSwapperLittleEndian : public omiSwapperFixedPolicy<OMI_SWAPPER_SWAP_REQUIRED(omiSwapper::LittleEndianType)>
{
};

class omiSwapperBigEndian : public omiSwapperFixedPolicy<OMI_SWAPPER_SWAP_REQUIRED(omiSwapper::BigEndianType)>
{
};

#endif