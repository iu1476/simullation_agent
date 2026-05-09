/* -*- mode: c++ -*- */
#ifndef AIOOSTREAM_H
#define AIOOSTREAM_H

// Begin local includes
#include <aioIOS.h>
#include <qglobal.h>

class aioistream;

class aioostream : public aioios
{
public:
    aioostream() {}

    aioostream(FILE* fptr, bool adopt_me = false) { attach(fptr, adopt_me); }

    aioostream(int fd) { adopt(fd); }

    aioostream& operator<<(aioostream& (*_f)(aioostream&))
    { 
        (*_f)(*this);
        return *this;
    }

    aioostream& copy(aioistream&);
    aioostream& flush();
    aioostream& print(const char*);
    aioostream& print_address(const void*);
    aioostream& print_int(int);
    aioostream& print_u_int(unsigned int);
    aioostream& print_int64(qint64);
    aioostream& print_u_int64(quint64);
    aioostream& print_double(double);
    aioostream& put(char c);
    aioostream& write(const char*, int);
    aioostream& adopt(int fd);

    // Depricated interface -- no-op
    aioostream* rdbuf() { return this; }

protected:
    void postmortem();
private:
    int getAlignFrmt(char* fmt, int start = 0, bool skipFmtId = false);
};

#endif // AIO_OSTREAM_H
