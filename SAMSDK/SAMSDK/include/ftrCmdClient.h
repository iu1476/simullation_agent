/* -*- mode: c++ -*- */
#ifndef ftrCmdClient_h
#define ftrCmdClient_h

// Begin local includes
#include <QString>

class ftrCmdClient
{
public:

    // Constructor, Destructor
    ftrCmdClient(const QString& modelName);
    virtual ~ftrCmdClient();

    QString GetModelName() const { return _modelName; }

private:
    QString _modelName;
};

#endif  // #ifdef ftrCmdClient_h
