#ifndef omuAtom_h
#define omuAtom_h

#include <qglobal.h>


class omuAtom
{
public:

    // Call the constructor everywhere you need a way to compare with
    // an existing atom.  If you give it a string that has never been
    // used before to create an atom, then it returns an invalid atom.

    omuAtom(const char*);
    ~omuAtom();

    omuAtom(const omuAtom&);
    omuAtom& operator=(const omuAtom&);
    omuAtom(uint);

    // An invalid atom is one which never compares equal with any
    // other atom (even another invalid atom).  This is created if
    // you use a bad string in a constructor, or if you copy an
    // invalid atom.
    bool IsValid() const { return number != 0; }
    bool IsInvalid() const { return number == 0; }

    bool operator==(const omuAtom& a)
    {
        return number != 0 && (number == a.number);
    }
    bool operator!=(const omuAtom& a)
    {
        return number == 0 || (number != a.number);
    }

    const char* String() const;
    operator uint() const { return number; }

    // CreateAtom(): Create an atom for a new string.
    // CreateAtom should be used only during initialization.

    static bool CreateAtom(const char*);

private:
    // Disallow ordering operators by making them private.
    bool operator<(const omuAtom&);
    bool operator<=(const omuAtom&);
    bool operator>(const omuAtom&);
    bool operator>=(const omuAtom&);

private:
    uint number;
};

#endif