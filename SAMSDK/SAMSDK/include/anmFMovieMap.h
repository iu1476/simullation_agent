#ifndef anmFMovieMap_h
#define anmFMovieMap_h

// Begin local includes

#include <omiSingleton.h>

#include <cowMap.h>
#include <cowListString.h>

class anmFMovie;

typedef anmFMovie* anmFMoviePtr;
COWMAP_ITER_DECL(QString, anmFMoviePtr, anmFMovieMapData);

class anmFMovieMap : public omiSingleton<anmFMovieMap>
{
public:
    ~anmFMovieMap();

    bool IsMember(const QString& name);
    int  Size() { return m_mapMovies.Size(); }
    cowListString GetNames();
    bool Insert(const QString& name, anmFMovie* pMovie);
    anmFMovie* Get(const QString& name);
    const anmFMovie* ConstGet(const QString& name);
    bool Delete(const QString& name);
    bool Remove(const QString& name);

private:
    friend class omiSingleton<anmFMovieMap>;

    anmFMovieMap();

    anmFMovieMapData m_mapMovies;

};


#endif // anmFMovieMap_h