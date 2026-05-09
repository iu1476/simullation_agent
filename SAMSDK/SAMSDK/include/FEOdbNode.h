#ifndef _FE_ODBNODE_H_
#define _FE_ODBNODE_H_


#include <string>
#include <vector>

class FEOdbNode
{
public:
    FEOdbNode(std::vector<float> coords, int label = -1);
    // member access

public:
    int                     label;
    std::string             instanceName;
    std::vector<float>      coordinates;
};

#endif