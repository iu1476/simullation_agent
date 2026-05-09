/* -*- mode: c++ -*- */
#ifndef AIOISTREAM_H
#define AIOISTREAM_H

// Begin local includes
#include <aioIOS.h>
#include <qglobal.h>

class aioistream : public aioios
{
public:
    aioistream() {}

    aioistream(FILE* fptr, bool adopt_me = false)
    {
        attach(fptr, adopt_me);
    }

    aioistream(int fd)
    {
        adopt(fd);
    }

    int get();
    // We do not support reading upto an arbitrary delimiter, we always read 
    // to the newline character.
    aioistream& getline(char* buf, int count);
    int peek();
    aioistream& putback(char);
    int read(char*, int);
    aioistream& scan_string(char*);
    char scan_char();
    int scan_int();
    unsigned int scan_u_int();
    qint64 scan_int64();
    quint64 scan_u_int64();
    double scan_double();
    float scan_float();

    aioistream& ignore(int, int = EOF);
    aioistream& adopt(int fd);

    // Depricated interface -- no-op
    aioistream* rdbuf() { return this; }

protected:
    void postmortem();
};

#endif // aioIStream_H
