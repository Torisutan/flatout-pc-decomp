// Color with four bytes.
// File name: inferred.
#ifndef COLOR_H
#define COLOR_H

// name: inferred - 0x4e7910 stores the four bytes one by one, 0x4e4bf0 builds the whole value
class Color
{
public:
	Color() {}
	~Color() {}	// evidence: 0x4d3ef0 keeps the number of the colors in front of the array
	Color(int r, int g, int b, int a) { m_value = (a << 24) | ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF); }

	// name: inferred - 0x4df1c0 packs the parts first and takes them out again
	void Set(unsigned int argb)
	{
		m_red = argb >> 16;
		m_green = argb >> 8;
		m_blue = argb;
		m_alpha = argb >> 24;
	}
	void Set(int r, int g, int b, int a)
	{
		m_red = r;
		m_green = g;
		m_blue = b;
		m_alpha = a;
	}

	union
	{
		unsigned int m_value;	// +0x00
		struct
		{
			unsigned int m_blue : 8;	// bit fields: 0x4e35d0 reads m_green as a shifted value, 0x4de740 fills them with xor and masks
			unsigned int m_green : 8;
			unsigned int m_red : 8;
			unsigned int m_alpha : 8;
		};
	};
};

#endif
