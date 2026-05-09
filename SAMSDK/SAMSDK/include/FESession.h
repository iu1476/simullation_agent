#ifndef FE_Session_h
#define FE_Session_h

#include <string>
#include <map>

class FEOdb;
class FESession
{
public:
    static FESession* instance();
    static void Finalize();

private:
    static FESession* myInstance;

private:
    FESession();
    virtual ~FESession();

public:
    FEOdb* Odb(const char* name, const char* path = "", const char* analysisTitle = "", const char* reserved= "");
public:
    void saveOdb(const char* odbName, const char* path);
    void removeOdb(const char* odbName);
	void importHDF5File(const char* name);

	FEOdb* importHDF5FileOdb(const char* name);
	/*FEOdb* importOdbFile(const char* name);

#ifdef _WIN32 
	FEOdb* importCGNSFile(const char* name);
#endif*/

public:
    std::map< std::string, FEOdb*> odbs;
};

#endif