#ifndef utlLongKey_h
#define utlLongKey_h

// Begin local includes


// Non-member functions
class LongKey;

/// Non-member overloaded OR operator.
LongKey operator |(const LongKey &lhs, const LongKey &rhs);

/// Non-member overloaded AND operator.
LongKey operator &(const LongKey &lhs, const LongKey &rhs);

/// Non-member overloaded comparison operator (==).
bool operator ==(const LongKey &lhs, const LongKey &rhs);

/// Non-member overloaded comparison operator (!=).
bool operator !=(const LongKey &lhs, const LongKey &rhs);

/// Non-member comparison operator (>).
bool operator >(const LongKey &lhs, const LongKey &rhs);

/// Non-member comparison operator (<).
bool operator <(const LongKey &lhs, const LongKey &rhs);


//
// This class simulates a 128 bit field by storing to 32 bit integers.
// Compare functions and bitwise operators are supported.
//

class LongKey
{
public:

    /// Constructor.
    LongKey();

    /// Copy constructor.
    LongKey( const LongKey &copy);
    
    /// Destructor.
    ~LongKey(){}

    /// Sets the bits given an integer value.
    void setBit(const unsigned int value);

    /// Sets the bits.
    void setBits(unsigned int num, const unsigned int *values);

    /// Is this value part of bit field?
    bool hasBit(unsigned int value) const;

    /// Overloaded assignment operator (=).
    LongKey &operator =(const LongKey &copy);

    /// Overloaded assignment operator (&=).
    LongKey &operator &=(const LongKey &copy);

    /// Overloaded assignment operator (|=).
    LongKey &operator |=(const LongKey &copy);

public:

    /// Bits.
    unsigned int bits[4];
};


#endif




