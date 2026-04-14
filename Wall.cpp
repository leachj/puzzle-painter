#include "Wall.h"
#ifdef WIN32
#include <Windows.h>
#define M_PI 3.14159265f
#endif
#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif
#include <SDL.h>
#include <SDL_image.h>
#include "framework.h"
#include "Textures.h"


char * wallTextureNames[] = {"models/wall.jpg", "models/concrete.jpg","models/paper.jpg"};
int textures[] = {-1,-1,-1};
#define numTextures 3;

int Wall::getNumber()
{
	return 3;
}

Wall::Wall(int i)
{
	id = i;
	if(textures[id] == -1)
	{
		textures[id] = Textures::load_texture(wallTextureNames[id]);
	}
	texture = textures[id];
}

Wall::~Wall(void)
{
}

void Wall::render(void)
{
    glColor3f(1,1,1);
   GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
   GLfloat mat_shininess[] = { 50.0 };
   glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
   glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

   glBindTexture(GL_TEXTURE_2D, texture);

    glEnable(GL_TEXTURE_2D);

    static const float front_vertices[] = {
        0.f, 0.f, 1.f,
        1.f, 0.f, 1.f,
        1.f, 1.f, 1.f,
        0.f, 1.f, 1.f,
    };
     static const float texturePoints[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,
    };
	glNormal3f(0, 0, 1);
    glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
    glVertexPointer(3, GL_FLOAT, 0, front_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float left_vertices[] = {
        0.f, 0.f, 0.f,
        0.f, 0.f, 1.f,
        0.f, 1.f, 1.f,
        0.f, 1.f, 0.f,
    };
	glNormal3f(-1, 0, 0);
    glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
    glVertexPointer(3, GL_FLOAT, 0, left_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float right_vertices[] = {
        1.f, 0.f, 1.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        1.f, 1.f, 1.f,
    };
	glNormal3f(1, 0, 0);
    glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
    glVertexPointer(3, GL_FLOAT, 0, right_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float top_vertices[] = {
        0.f, 1.f, 1.f,
        1.f, 1.f, 1.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,
    };
	glNormal3f(0, 1, 0);
    glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
    glVertexPointer(3, GL_FLOAT, 0, top_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float bottom_vertices[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 0.f, 1.f,
        0.f, 0.f, 1.f,
    };
	glNormal3f(0, -1, 0);
    glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
    glVertexPointer(3, GL_FLOAT, 0, bottom_vertices);
    glDrawArrays(GL_QUADS, 0, 4);
    glDisable(GL_TEXTURE_2D);
}
void Wall::tick(void)
{

}

bool Wall::collide(void)
{
    if(id == 2)
    {
        Position oldPos = getPosition(this);
        removeBlock(oldPos);
        return false;
    }

    return true;

}

int Wall::getId(void)
{
    return id;
}
