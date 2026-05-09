/* -*- mode: c++ -*- */
#ifndef omuSymbolicConstantData_h
#define omuSymbolicConstantData_h

//
// Includes
//
#include <assert.h>

//
// Begin Local Includes
//
#include <QString>
//
// Class definition
//


class omuSymbolicConstantData
{
public:
    omuSymbolicConstantData(QString name, unsigned int _id = 0);
    omuSymbolicConstantData(unsigned int id);
    omuSymbolicConstantData()
        : id(0) {}
    ~omuSymbolicConstantData() {}

    const char* getText() const;
    unsigned int getId() const;

    // copy constructor
    omuSymbolicConstantData(const omuSymbolicConstantData& sc)
        : id(sc.id) {}

    omuSymbolicConstantData& operator=(const omuSymbolicConstantData& sc)
    {
        if (&sc == this) {
            return *this;
        }

        id = sc.id;
        return *this;
    }

    bool operator==(const omuSymbolicConstantData sc)
    {
        return (id == sc.id);
    }

    static char* TypeName() { return "SymbolicConstantData"; }

protected:
    unsigned int id;
};

#endif // omu_SymbolicConstantData_h
