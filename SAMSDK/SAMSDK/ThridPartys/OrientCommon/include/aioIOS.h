/* -*- mode: c++ -*- */
#ifndef AIOIOS_H
#define AIOIOS_H

// Begin local includes
#include <aioFILEfwd.h>

class aioios
{
public:
    enum io_state {
        goodbit = 0x00,
        eofbit = 0x01,
        failbit = 0x02,
        badbit = 0x04
    };

    enum seek_dir { beg = 0, cur = 1, end = 2 };

    enum { append = 0, safe = 1 };

    enum {
        left = 0x0002,
        right = 0x0004,
        dec = 0x0010,
        oct = 0x0020,
        hex = 0x0040,
        showpoint = 0x0100,
        scientific = 0x0800,
        fixed = 0x1000,
        tempWidth = 0x2000
    };

    enum { basefield = dec | oct | hex };
    enum { adjustfield = left | right };
    enum { floatfield = scientific | fixed };

    // Destructor must be inline to avoid generated call to operator delete.
    virtual ~aioios() { if (m_adopted) close(); }

    int getprecision() const { return m_precision; }
    aioios& setprecision(int p) { m_precision = p; return *this; }

    int getwidth() const { return m_width; }

    // The iostream implementation resets the width to 0 (default) after
    // every write operation. We consider the iostream behavior as non 
    // practical, thus if you call setwidth(int) the width is applied to 
    // every output operation following the setwidth call. To get the 
    // iostream behavior call setwidth(int, fasle) or use the setw(int)
    // manipulator.
    aioios& setwidth(int w, bool permWith = true)
    {
        m_width = w;
        if (!permWith)
            m_flags |= tempWidth;
        return *this;
    }

    unsigned int setf(int lFlags, int lMask = 0);
    unsigned int unsetf(int lFlags);

    int  bad() const { return m_state & badbit; }
    int  eof() const { return m_state & eofbit; }
    int  fail() const { return m_state & (badbit | failbit); }
    int  good() const { return m_state == 0; }

    void clear(int mask = 0) { m_state = mask; }

    // Depricated interfaces -- use get* and set*.
    int precision() const { return getprecision(); }
    aioios& precision(int p) { return setprecision(p); }

    int width() const { return getwidth(); }
    // NOTE: This behaves differently than iostreams, 
    // see comments for setwidth()
    aioios& width(int w) { return setwidth(w); }

    bool is_open() const { return m_fp != 0; }
    int fd() const;
    FILE* fptr() const;

    aioios& attach(FILE* fptr, bool adopt_me = false);
    bool close(); // return true if failed

protected:
    aioios();

    FILE* m_fp; // 0, 0
    int     m_flags; // 8, 2
    int     m_state; // 12, 3
    int     m_precision; // 16, 4
    int     m_width; // 20, 5
    bool    m_adopted; // 24, 24
};


#endif // aioIOS_H