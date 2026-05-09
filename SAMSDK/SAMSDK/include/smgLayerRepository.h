/* -*- mode: c++ -*- */
#ifndef smgLayerRepository_h
#define smgLayerRepository_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: smgLayerRepository.h
// 
// Description:
//    SceneManagers use this class to maintain the list of layers
//    associated withe with each viewport. The repository adopts 
//    scenes added to the layers.
//     
//

//
// Begin Local Includes
//
#include <smgLayer.h>
#include <cowListString.h>

class smgLayerRepository;

class smgLayerRepositoryIterator
{
public:
    smgLayerRepositoryIterator(const smgLayerRepository& layerRep);

    void   First();

    void   Next();

    bool   IsDone() const;

    bool   HasCurrentLayer() const;

    const smgLayer& CurrentLayer() const;

    int CurrentVpId() const;

    const QString& CurrentLayerName() const;


private:
    smgViewportToLayerMapIT   viewportIterator;
    smgLayerListIT            layerIterator;

    smgLayerRepositoryIterator(const smgLayerRepositoryIterator&);
    smgLayerRepositoryIterator& operator=(const smgLayerRepositoryIterator&);
};


class smgLayerRepository
{

public:
    smgLayerRepository() {}

    bool Exists(int vpid, const QString name) const;

    /// insert layer with the given name in the given viewport
    void Insert(int vpid, const QString name, smgLayer);

    /// fetch layer with the given name in the given viewport
    smgLayer& Get(int vpid, const QString name);

    /// Destroy the layer in the given viewport with the given name.
    void Remove(int vpid, const QString name);

    /// Destroy the layers and the layermap for given viewport
    void Remove(int vpid);

    smgLayerList GetLayerMap(int vpid) const;

    ///Get ordered List of layer names
    cowListString GetLayerNames(int vpid) const;
    ///Move Layer before other layer in ordered list 
    //- returns:new position,-1 if not changed
    int MoveBefore(int vpId, const QString name, const QString placeName);
    ///Move Layer after other layer in ordered list - 
    //returns:new position,-1 if not changed
    int MoveAfter(int vpId, const QString name, const QString placeName);
    ///Checks the order of the sublist and reorders the layer if needed
    bool CheckOrder(int vpId, cowListString& subList);

private:
    smgViewportToLayerMap vpToLayerMap;

    friend class smgLayerRepositoryIterator;
};

#endif