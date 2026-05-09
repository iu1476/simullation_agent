/* -*- mode: c++ -*- */
#ifndef aioiostream_h
#define aioiostream_h

// Begin local includes
#include <aioIStream.h>
#include <aioostream.h>
#include <QString>

#define cin aiocin
#define cout aiocout
#define cerr aiocerr

#ifndef AIO_GLOBAL
#  ifdef WIN32
#    define AIO_GLOBAL __declspec(dllimport)
#  else
#    define AIO_GLOBAL extern
#  endif
#endif

AIO_GLOBAL aioistream aiocin;
AIO_GLOBAL aioostream aiocout;
AIO_GLOBAL aioostream aiocerr;

inline aioostream& operator<<(aioostream& uos, const QString& str)
{
    QByteArray arr = str.toUtf8();
    return uos.print(arr.constData());
}

inline aioostream& operator<<(aioostream& uos, const char* str)
{
    return uos.print(str);
}

inline aioostream& operator<<(aioostream& uos, char c)
{
    return uos.put(c);
}

inline aioostream& operator<<(aioostream& uos, signed char s)
{
    // If one goes through the trouble to declare a signed char
    // it is assumed that one want integers and not charecters. Thus
    // we reformat here and print an int.
    return uos.print_int(s);
}

inline aioostream& operator<<(aioostream& uos, unsigned char u)
{
    // Treat unsigned char as a printable character for now.
    return uos.put(u);
}

inline aioostream& operator<<(aioostream& uos, int i)
{
    return uos.print_int(i);
}

inline aioostream& operator<<(aioostream& uos, unsigned int u)
{
    return uos.print_u_int(u);
}

inline aioostream& operator<<(aioostream& uos, qint64 l)
{
    return uos.print_int64(l);
}

inline aioostream& operator<<(aioostream& uos, quint64 u)
{
    return uos.print_u_int64(u);
}

inline aioostream& operator<<(aioostream& uos, double d)
{
    return uos.print_double(d);
}

inline aioostream& operator<<(aioostream& uos, float f)
{
    return uos.print_double(f);
}

inline aioostream& operator<<(aioostream& uos, const void* addr)
{
    return uos.print_address(addr);
}

inline aioostream& operator<<(aioostream& uos, aioistream& ios)
{
    return uos.copy(ios);
}

// Depricated interface -- use & form
inline aioostream& operator<<(aioostream& uos, aioistream* ios)
{
    return uos.copy(*ios);
}

inline aioostream& endl(aioostream& uos)
{
    return uos.put('\n').flush();
}

inline aioostream& flush(aioostream& uos)
{
    return uos.flush();
}

inline aioostream& dec(aioostream& uos)
{
    uos.setf(aioios::dec);
    return uos;
}

inline aioostream& hex(aioostream& uos)
{
    uos.setf(aioios::hex);
    return uos;
}

inline aioostream& oct(aioostream& uos)
{
    uos.setf(aioios::oct);
    return uos;
}

inline aioistream& operator>>(aioistream& uis, char* s)
{
    return uis.scan_string(s);
}

inline aioistream& operator>>(aioistream& uis, char& s)
{
    // Cannot call get here as it might return EOF and we cannot deal with 
    // this condition here.
    s = uis.scan_char();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, signed char& s)
{
    // A signed char is treaded as integer (8 bits)
    s = uis.scan_int();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, unsigned char& u)
{
    // Do not call get since we do not know what to do if we hit EOF
    // here
    u = uis.scan_char();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, int& i)
{
    i = uis.scan_int();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, unsigned int& u)
{
    u = uis.scan_u_int();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, qint64& l)
{
    l = uis.scan_int64();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, quint64& ul)
{
    ul = uis.scan_u_int64();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, double& i)
{
    i = uis.scan_double();
    return uis;
}

inline aioistream& operator>>(aioistream& uis, float& f)
{
    f = uis.scan_float();
    return uis;
}


// Class to act as return type for aioostream maninpulators.
struct uo_int {
    uo_int(aioostream& (*f)(aioostream&,int), int t) : _fp(f), _tp(t) {}
    aioostream& (* _fp)(aioostream&,int);
    int _tp;
};

// Insertion operator to support ostream manipulators.
inline aioostream& operator<<(aioostream& s, const uo_int& sm)
{
    return (*sm._fp)(s,sm._tp);
}

// The following functions support the manipulators below. These must be
// defined out-of-line because some compilers (e.g., aCC) will generate
// numerous statics because the manipulators need to take their address.
aioostream& aiosetprecision(aioostream& s, int pre);
aioostream& aiosetwidth(aioostream& s, int wid);
aioostream& aioresetiosflags(aioostream& s, int flg);
aioostream& aiosetiosflags(aioostream& s, int flg);

// These are the manipulators supplied by iomanip. They are implemented 
// here for convenience. All have the same behavior as the iostream 
// implementation. All but the setw() method are deprecated and will
// be removed when aio is fully integrated into ABAQUS
// - setfil() is not implemented as aio does not support the fill "feature". 
// - setbase() is not implemented since you can just as easyly call 
//   setf(aioios::hex) or setf(aioios::oct)
inline uo_int setprecision(int v)
{
    return uo_int(aiosetprecision, v);
}

inline uo_int setw(int v)
{
    return uo_int(aiosetwidth, v);
}

inline uo_int resetiosflags(int v)
{
    return uo_int(aioresetiosflags, v);
}

inline uo_int setiosflags(int v)
{
    return uo_int(aiosetiosflags, v);
}

#endif // AIO_IOSTREAM_H
