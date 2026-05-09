#ifndef FE_Ddb_h
#define FE_Ddb_h



#include <QString>
#include <QHash>

class FEDdbPart;
class FEDdbAssembly;

class FEDdbStep;

class FEDdb
{
public:
    FEDdb();
    ~FEDdb();

public:
    FEDdbPart* Part(const QString& name);
    FEDdbStep* Step(const QString& name, const QString& description);

public:
    QHash<QString, FEDdbPart*> parts;
    FEDdbAssembly* assembly;

    QHash<QString, FEDdbStep*> steps;
};

#endif