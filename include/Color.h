// Color with four bytes.
// File name: inferred.
#ifndef COLOR_H
#define COLOR_H

// name: inferred - 0x4e7910 stores the four bytes one by one, 0x4e4bf0 builds the whole value
class Color
{
public:
	Color() {}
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
		m_alpha = a;
		m_red = r;
		m_green = g;
		m_blue = b;
	}

	union
	{
		unsigned int m_value;	// +0x00
		struct
		{
			unsigned char m_blue;	// +0x00
			unsigned char m_green;	// +0x01
			unsigned char m_red;	// +0x02
			unsigned char m_alpha;	// +0x03
		};
	};
};

#endif
