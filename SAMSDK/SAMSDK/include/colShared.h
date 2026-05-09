#ifndef colShared_h
#define colShared_h

#include <colMisc.h>				// for INVALID marker

class colShared
{
public:
    inline colShared();			// Initialize ref_count=0
    inline ~colShared();			// Destructor

    inline int reference_count() const;		// query current ref_count
    inline int reference();			// inc ref_count
    inline int dereference();			// dec ref_count

    static inline int reference(colShared* ptr);	// noop if ptr=NULL
    static inline int dereference(colShared* ptr);

private:
    int ref_count;				// count of active references
};

// colShared() -- Default constructor initializes ref_count to 0

inline colShared::colShared()
    : ref_count(0)
{ }				// ref_count initially 0

// ~colShared -- Destructor is not virtual, so caller of dereference
//               must call delete on object ptr, with correct type.

inline colShared::~colShared()
{ }		// nothing

// reference_count() -- Query current ref_count

inline int colShared::reference_count() const
{
    return ref_count;
}

// reference() -- increment ref_count and return new count.

inline int colShared::reference()
{
    return ++ref_count;
}

// dereference() -- decrement ref_count and return new count.

inline int colShared::dereference()
{
    return --ref_count;
}

// Check pointers first, noop if ptr == NULL.

inline int colShared::reference(colShared* ptr)
{
    if (ptr)
        return ptr->reference();
    else
        return INVALID;
}

inline int colShared::dereference(colShared* ptr)
{
    if (ptr)
        return ptr->dereference();
    else
        return INVALID;
}

#endif // colShared_h