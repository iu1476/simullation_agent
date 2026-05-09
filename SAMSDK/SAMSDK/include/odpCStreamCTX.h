#ifndef odpCStreamCTX_h
#define odpCStreamCTX_h

#include <QString>

#include <odiCEnums.h>
#include <odpCUtils.h>

class odpCStreamCTX
{
public:
	odpCStreamCTX();
	odpCStreamCTX(const odpCStreamCTX&);
	~odpCStreamCTX();

	odpCStreamCTX& operator=(const odpCStreamCTX& context);
	bool operator==(const odpCStreamCTX&) const;
	bool operator!=(const odpCStreamCTX&) const;

public:
	calCColorMethodEnm ColorMethod() const { return colorMethod; }
	QString UniformColor() const { return uniformColor; }
	float LineThickness() const { return lineThickness; }
	bool UniformThicknessAcrossStreams() const { return uniformThicknessAcrossStreams; }
	bool ShowArrow() const { return showArrow; }
	int NumArrows() const { return numArrows; }

	void SetColorMethod(calCColorMethodEnm method) { colorMethod = method; }
	void SetUniformColor(const QString& color) { uniformColor = color; }
	void SetLineThickness(float thickness) { lineThickness = thickness; }
	void SetUniformThicknessAcrossStreams(bool tf) { uniformThicknessAcrossStreams = tf; }
	void SetShowArrow(bool tf) { showArrow = tf; }
	void SetNumArrows(int num) { numArrows = num; }

	void UpdateModifyCount() { modifyCount = odpCUtils::Instance().UpdateMaxObjectCount(); }

private:
	calCColorMethodEnm colorMethod; // 0, 0
	QString uniformColor; // 8, 1; 16, 2
	float lineThickness; // 24, 6
	bool uniformThicknessAcrossStreams; // 28
	bool showArrow; // 29
	int numArrows; // 32, 8
	uint modifyCount; // 36, 9
};

#endif