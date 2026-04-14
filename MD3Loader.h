#pragma once
#include "Enemy.h"
#ifdef WIN32
#include <Windows.h>
#define M_PI 3.14159265f
#endif
#include <libmd3/convert.h>
#include <libmd3/mesh.h>
#include <libmd3/structure.h>
#include <libmd3/loader.h>

class MD3Loader
{
public:
	MD3Loader(void);
	~MD3Loader(void);
	static void draw_md3_file(libmd3_file *);
	
};
