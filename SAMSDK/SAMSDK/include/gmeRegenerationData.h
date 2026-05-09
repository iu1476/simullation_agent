/* -*- mode: c++ -*- */
#ifndef gmeRegenerationData_h
#define gmeRegenerationData_h

// Begin local includes

#include <BasicConstants.h>
#include <cowIntTableInt.h>

// End local includes

class gmeMesh;


class gmeRegenerationData
{
public:

    gmeRegenerationData(const gmeMesh&);
    gmeRegenerationData(const gmeRegenerationData&);
    ~gmeRegenerationData();

    uint NumNodes() const { return _numNodes; }
    uint NumElems() const { return _numElems; }
    uint NumClasses() const { return _numClasses; }

    int NodeLabel(int idx) const {
        int label = -1;
        if (idx >= 0 && idx < _numNodes)
            label = (_nodeLabels ? _nodeLabels[idx] : idx + 1);
        return label;
    }
    int ElemLabel(int idx) const {
        int label = -1;
        if (idx >= 0 && idx < _numElems)
            label = (_elemLabels ? _elemLabels[idx] : idx + 1);
        return label;
    }

    int NumNodesInElem(int elem_index) const;
    const int* ElemConnectivity(int elem_index) const;

    int ElemIndexFromLabel(int elem_label) const;
    int NodeIndexFromLabel(int node_label) const;

private:
    gmeRegenerationData& operator=(const gmeRegenerationData&);
    void Init();

    uint _numNodes, _numElems, _numClasses; // 0, 0; 4, 1; 8, 2
    int* _nodeLabels, * _elemLabels; // 16, 2; 24, 3
    int** _connect;  // 32, 4 Stored as 1 block per class (#elems * #nodes/elem)
    int* _firstElem, * _numNodesPerElem;  // 40, 5; 48, 6 Stored by class

    mutable cowIntTableInt _nodeLabelMap, _elemLabelMap;
};


#endif   // ifndef gmeRegenerationData_h