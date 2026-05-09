/* -*- mode: c++ -*- */
#ifndef AIOOFSTREAM_H
#define AIOOFSTREAM_H

// Begin local includes
#include <aioostream.h>
#include <qglobal.h>

class aioofstream : public aioostream
{
public:
    aioofstream() {}

    aioofstream(char const* path, bool preMode = aioios::safe)
    {
        open(path, preMode);
    }

    aioofstream(FILE* fptr, bool adopt_me = false)
    {
        attach(fptr, adopt_me);
    }

    aioofstream(int fd)
    {
        adopt(fd);
    }

    aioofstream& open(const char* path, bool preMode = aioios::safe);
    aioofstream& seekp(qint64 pos, seek_dir = aioios::beg);
    qint64 tellp() const;
};

#endif // AIOOFSTREAM_H