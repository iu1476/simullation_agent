/* -*- mode: c++ -*- */
#ifndef akwSAMName_h
#define akwSAMName_h

// Begin Local Includes
#include <QString>

// Forward declarations
class QTextStream;

// Class definition
class akwSAMName
{
public:

    akwSAMName(const QString&);
    QString Printable() const;

    friend QTextStream& operator<< (QTextStream&, const akwSAMName&);
    static void SplitName(const QString& inName, QString& path, QString& name);

private:
    QString name;
};

QTextStream& operator<< (QTextStream&, const akwSAMName&);

#endif
