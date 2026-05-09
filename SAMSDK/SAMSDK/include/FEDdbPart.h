#ifndef FE_DdbPart_h
#define FE_DdbPart_h



#include <vector>

#include <QVector>
#include <QMap>
#include <QString>

#include <FESectionCategory.h>

class bmeMesh;
class FESectionCategory;

class FEDdbPart
{
public:
	FEDdbPart(const QString& partName);
	~FEDdbPart();

public:
	// python interface
	void addNodes(std::vector<std::vector<float>> nodeData);
	void addElements(std::vector<std::vector<int>> elementData, std::string type);
	void setMesh(bmeMesh* mesh);
public:
	// used efficently
	void addNodes(const QVector<float>& coords, QVector<int>& userLabels);
	void addElements(std::string& type, QVector<int>& connectivities, QVector<int>& userLabels, std::string sectionCategory = "");
	void addSectionCategory(FESectionCategory* sectionCategory);
	void computeBounding() const;
	bool hasBounding() const { return this->bounding; }
	double* getBoundingBox() const { return dBoundingBox; }

	FESectionCategory* getSectionCategory(QString name) const { return sectionCategories.value(name); }
	bmeMesh* getMesh() { return _mesh; };
	
public:
	QString name;
	const bmeMesh* mesh() const;
private:
	bool bounding;
	double* dBoundingBox;

	bmeMesh* _mesh;
	QMap<QString, FESectionCategory*> sectionCategories;
};

#endif