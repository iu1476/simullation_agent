/* -*- mode: c++ -*- */
#ifndef sesCAutoColorsCTX_h
#define sesCAutoColorsCTX_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <cowListString.h>
#include <omuVarrayPtr.h>
#include <sesCVpContext.h>
//
// Class definition
//

struct sesCAutoColors
{
    sesCAutoColors();
    ~sesCAutoColors();

    cowListString m_autoColorList; // 0
    cowListString m_defaultAutoColorList; // 32
};

class sesCAutoColorsCTX : public omiSingleton<sesCAutoColorsCTX>
{
    friend class omiSingleton<sesCAutoColorsCTX>;

public:
    sesCAutoColorsCTX();
    ~sesCAutoColorsCTX() {};

    void SetAutoColorList(const cowListString&, bool useXy = false);
    const cowListString& GetAutoColorList(bool useXy = false) const;
    cowListString& GetAutoColorList(bool useXy = false);
    const cowListString& GetDefaultAutoColorList(bool useXy = false) const;
    int GetLength(bool useXy = false) const;

private:
    sesCAutoColors m_nonXyColors; // 0
    sesCAutoColors m_xyColors; // 64
};

#endif  // #ifdef sesCAutoColorsCTX_h