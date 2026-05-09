/* -*- mode: c++ -*- */
#ifndef modCButtonMethodImpl_h
#define modCButtonMethodImpl_h


// Begin local includes

#include <modCMethodImpl.h>
#include <cowListString.h>

// Class definition

class modCButtonMethodImpl : public modCMethodImpl
{
public:

    modCButtonMethodImpl(
        const cowListString& regNameList,
        const cowListString& mb3NameList,
        const cowListString& aliases
    );
    ~modCButtonMethodImpl();

    int GetIndex() const { return m_selectedIndex; }
    const QString& GetLabel() const
    {
        return m_regBtnNames.ConstGet(m_selectedIndex);
    }
    const QString& GetMB3Label() const
    {
        return m_mb3BtnNames.ConstGet(m_selectedIndex);
    }

protected:

    int m_selectedIndex; // 24, 6
    cowListString m_regBtnNames; // 32
    cowListString m_mb3BtnNames; // 64
    cowListString m_buttonAliases; // 96
};


#endif  // #ifdef modCButtonMethodImpl_h