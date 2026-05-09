/* -*- mode: c++ -*- */
#ifndef gmlSatFile_h
#define gmlSatFile_h
//
// Begin Local Includes
//
#include <gmlFile.h>

class gmlSatFile : public gmlFile
{
public:
    gmlSatFile(const QString& fileN, const QString& IO);

    ~gmlSatFile();

    // needed from base class
    bool ReadEntityList(caxENTITY_LIST*& caxEntList);
    bool WriteEntityList(caxENTITY_LIST* caxEntList);

    double ObtainUnitAdjustment() { return 1.0; }
    bool PrepareFile() { return true; }
    bool ReadHeader();
    bool Scan();
    bool SetLegal();
    QString Extension();

    // specialization
    void SetVersion(
        int major,
        int minor
    );

private:
    int _majorVersion;
    int _minorVersion;
};


#endif