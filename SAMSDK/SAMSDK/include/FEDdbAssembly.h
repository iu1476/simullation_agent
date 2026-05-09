#ifndef FE_DdbAssembly_h
#define FE_DdbAssembly_h



#include <vector>
#include <string>

#include <QHash>
#include <QMap>
#include <QString>

class bmeMesh;
class FEDdbPart;
class FEDdbPartInstance;
class FEDdbSet;

class FEDdbAssembly
{
public:
	FEDdbAssembly();
	~FEDdbAssembly();

public:
	FEDdbPartInstance* Instance(const std::string& name, FEDdbPart* object = 0);
	void addElements(std::vector<std::vector<int>> elementData, std::string type);
	void addNodes(std::vector<std::vector<float>> nodeData);
    FEDdbSet* Nset(const QString& name, std::vector<std::pair<std::string, std::vector<int>>> labels, bool internal = false, bool unsorted = false);
    FEDdbSet* Elset(const QString& name, std::vector<std::pair<std::string, std::vector<int>>>, bool internal = false);

public:
	const bmeMesh* mesh() const;

private:
	bmeMesh* _mesh;

public:
	QHash<QString, FEDdbPartInstance*> instances;
    QHash<int, FEDdbSet*> setList;
};


#endif