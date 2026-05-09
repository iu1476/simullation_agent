/* -*- mode: c++ -*- */
#ifndef sesCPickOptions_h
#define sesCPickOptions_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <sesCPickGC.h>

//
// Class definition
//

class sesCPickOptions : public omiSingleton<sesCPickOptions>
{
    friend class omiSingleton<sesCPickOptions>;

public:
    sesCPickOptions();
    ~sesCPickOptions() {};

    const sesCPickGC& GetPickGC()const;
    sesCPickGC& GetPickGC();
    void InitializePickGC();

private:
    sesCPickGC _pickGC;
};

#endif  // #ifdef sesCPickOptions_h