/* -*- mode: c++ -*- */
#ifndef AIOIFSTREAM_H
#define AIOIFSTREAM_H

// Begin local includes
#include <aioIStream.h>

class aioifstream : public aioistream
{
public:
    aioifstream() {}

    aioifstream(char const* path)
    { open(path); }

    aioifstream(FILE* fptr, bool adopt_me = false)
    { attach(fptr, adopt_me); }

    aioifstream(int fd)
    { adopt(fd); }

    aioifstream& open( const char* path);
    aioifstream& seekg(qint64 pos, seek_dir dir = aioios::beg);
    qint64 tellg() const;
};

#endif // aioIFStream_H
