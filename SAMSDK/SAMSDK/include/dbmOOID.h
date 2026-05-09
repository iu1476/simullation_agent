/*   -*- mode: c++ -*-   */
#ifndef dbmOOID_h
#define dbmOOID_h

// Begin local includes
#include <typTypeTag.h>

class bioOfilter;
class bioIfilter;
class pntPrettyPrint;

class dbmDDBC;

class dbmOOID
{
public:
    dbmOOID();
    ~dbmOOID();

    inline bool operator< (const dbmOOID& rhs) const;
    inline bool operator==(const dbmOOID& rhs) const;
    inline bool operator!=(const dbmOOID& rhs) const;

    uint Seq() const { return seq; }

    static dbmOOID DefCtor(void);

    // Database Interface.
    typTypeTag             DynTypeId() const;
    static typTypeTag      TypeId();

    void ReadData(bioIfilter& ifilt);
    void WriteData(bioOfilter& ofilt) const;

private:
    // is friend so can use special OID ctor below
    friend class dbmDDBC;

    // special OID ctor for constructing rootOID, versionOID, etc..
    dbmOOID(int p, int c, uint s)
        : pid(p), clock(c), seq(s)
    { }

    int pid; // 0, 0
    int clock; // 4, 1
    uint seq; // 8, 2

    static int ProcessID(void);
    static int FetchProcessID(void);
};

// streaming for dbmOOID
bioIfilter& operator>>(bioIfilter& ifilt, dbmOOID& obj);
bioOfilter& operator<<(bioOfilter& ofilt, const dbmOOID& obj);
pntPrettyPrint& operator<<(pntPrettyPrint& pp, const dbmOOID& obj);

inline bool dbmOOID::operator< (const dbmOOID& rhs) const
{
    return seq < rhs.seq || (seq == rhs.seq && (
        clock < rhs.clock || (clock == rhs.clock &&
            pid < rhs.pid)));
}

inline bool dbmOOID::operator==(const dbmOOID& rhs) const
{
    return ((pid == rhs.pid) && (clock == rhs.clock) && (seq == rhs.seq));
}

inline bool dbmOOID::operator!=(const dbmOOID& rhs) const
{
    return ((pid != rhs.pid) || (clock != rhs.clock) || (seq != rhs.seq));
}

#endif /* dbmOOID_h */