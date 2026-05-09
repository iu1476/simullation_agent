#ifndef romCounter_h
#define romCounter_h

// Begin local includes

// romCounter is a private data structure which is maintained by the 
// romCountedHld class template. It holds a reference count.

class romCounter
{
    int references;

public:
    romCounter() : references(1) {}
    int References() { return references; }
    int Increment() { return references++; }

    // The Decrement method validates the reference count. If it is illegal,
    // it calls AssertPositive, which will abort. This technique minimizes
    // the overhead of assert.
    //
    void AssertPositive() const;

    // The Decrement method returns the remaining number of references; a
    // zero return value indicates the the referent and romCounter should be
    // deleted.
    //
    int Decrement() {
#ifndef NDEBUG
        if (references <= 0) AssertPositive();
#endif
        return --references;
    }

    // Since we allow derivation from this class, it may participate
    // in copy and assignment. These MUST be no-ops for this class,
    // so they MUST be implemented as below.
    //
    romCounter(const romCounter&) : references(1) {}
    const romCounter& operator=(const romCounter&) const { return *this; }

    // The AbortNoValue method is provided to service all instantiations of
    // the romCountedHld class template. It aborts with an assertion
    // failure stating that no value was defined.
    //
    static void AbortNoValue();
};

#endif // romCounter_h