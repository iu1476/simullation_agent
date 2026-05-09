#ifndef g3dColorUtils_h
#define g3dColorUtils_h

typedef	struct _RGB {
	unsigned short r, g, b;
} RGB;

typedef	struct _HSV {
	float	h, s, v;	/* [0, 1] */
} HSV;

typedef struct _CMY {
	unsigned short c, m, y;
} CMY;

extern RGB	RGBWhite, RGBBlack;

extern "C" {
	RGB	MixRGB(RGB r, float alpha, RGB s, float beta);
	RGB	MixHSV(RGB r, float alpha, RGB s, float beta);
	RGB	HSVToRGB(HSV hsv);
	HSV	RGBToHSV(RGB rgb);
	float	RGBDist(RGB r, RGB s);
	RGB	PctToRGB(float rr, float gg, float bb);
	HSV	PctToHSV(float hh, float ss, float vv);
	RGB	CMYToRGB(CMY cmy);
	CMY	RGBToCMY(RGB rgb);
}

#endif