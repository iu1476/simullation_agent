/* -*- mode: c++ -*- */
#ifndef PythonSAMifpInputFileIntObj_h
#define PythonSAMifpInputFileIntObj_h

// Begin local includes

#include <QString>
#include <omuInterfaceObj.h>
#include <cowListString.h>

//

class PythonSAMifpInputFileIntObj : public omuInterfaceObj
{
public:

    PythonSAMifpInputFileIntObj(const omuShortcut&,
        QString file,
        QString directory = QString());
    virtual omuPrimitive* Copy() const;

    omuPrimitive* File() const;
    omuPrimitive* Directory() const;
    omuPrimitive* Includes() const;
    omuPrimitive* MissingIncludes() const;
    omuPrimitive* Parse(omuArguments&);

    omuPrimitive* SetFile(omuArguments&);
    omuPrimitive* SetDirectory(omuArguments&);
    omuPrimitive* SetIncludes(omuArguments&);
    omuPrimitive* SetMissingIncludes(omuArguments&);

    static const char* TypeName();

private:

    QString m_file;
    QString m_directory;
    cowListString m_includes;
    cowListString m_missingIncludes;
};

#endif  // #ifdef PythonSAMifpInputFileIntObj_h