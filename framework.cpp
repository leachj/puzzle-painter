// This file may be redistributed and modified only under the terms of
// the GNU General Public License (See COPYING for details).
// Copyright (C) 2000,2004 Alistair Riddoch

#ifdef WIN32
#include <Windows.h>
#define M_PI 3.14159265f
#endif

#include <libmd3/convert.h>
#include <libmd3/mesh.h>
#include <libmd3/structure.h>
#include <libmd3/loader.h>

#include <SDL_mixer.h>

#include "framework.h"

#include <SDL.h>
#include <SDL_image.h>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif


#include "Block.h"
#include "BlockFactory.h"
#include "MD3Loader.h"
#include "SoundPlayer.h"
#include "Textures.h"

#include <cassert>
#include "font.h"

#include <iostream>
#include <fstream>
#include <string>

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <vector>
#include <ctime>

#define NUMLEVELS 6
int level = 0;

int score = 0;
time_t startTime = 0;
bool scoreCalculated = false;

float xpos = 0;
float ypos = 0;
float zpos = 60;

int move;
#define LANDSCAPE 0
#define TOP 1
#define NUMMODES 2

int camMode = LANDSCAPE;
#define LEFT 1
#define RIGHT 2
#define FORWARD 3
#define BACK 4
#define NONE 0
#define BORDER 10
#define NUMTYPES 3

#define MENU 0
#define GAME 1
#define GAMEOVER 2
#define GOAL 3
#define COMPLETE 4
#define EDITOR 5
#define HELP 6
int mode = MENU;

const char * levelName;
int startx = 1;
int starty = 1;
std::string musicFile;
// Constants

std::vector<std::string>  * explanation;
std::vector<std::string> * help;

static const int screen_width = 800;
static const int screen_height = 600;

// Number of squares in the grid. The number of points is this number +1.

// Number of milliseconds between steps in the game model.
static const int step_time = 200;

// Structure to hold the properties of a single square on the grid.
// If you want to add more information to the grid, add new members here.
typedef struct block_properties {
    bool block;
    Block * type;
} BlockProperties;

PlayerProperties pProperties;

// Current blocks on the grid, stored as true if there is a block at the
// given localtion.
BlockProperties properties[grid_width][grid_height];

// Flag used to inform the main loop if the program should now terminate.
// Set this to true if its done.
static bool program_finished = false;
static SDL_Window * sdl_window = NULL;
static SDL_GLContext gl_context = NULL;

// Calculated frames per second to display. Very useful feedback when
// debugging graphics performance problems.
int average_frames_per_second;

// Texture handles for the texture used to handle printing text on the
// screen.
GLuint textTexture;
GLuint textBase;

BlockFactory * factory = new BlockFactory();

float camera_rotation = 0.0f;

// Basic model.
static libmd3_file * basic_model = 0;

// Default light.
static GLfloat world_light_position[] = {0.0f, 5.0f, 0, 0.0f};
static GLfloat world_light_ambient[]  = {0.1f, 0.1f, 0.1f, 1.0f};
static GLfloat world_light_diffuse[]  = {1.0f, 1.0f, 1.0f, 1.0f};
static GLfloat world_light_specular[] = {0.0f, 0.0f, 0.0f, 1.0f};

//static GLfloat cam_light_ambient[]  = {0.0f, 0.0f, 0.0f, 1.0f};
//static GLfloat cam_light_diffuse[]  = {0.5f, 0.5f, 0.5f, 1.0f};
//static GLfloat cam_light_specular[] = {0.0f, 0.0f, 0.0f, 1.0f};

//static GLfloat spot_light_ambient[]  = {0.0f, 0.0f, 0.0f, 1.0f};
//static GLfloat spot_light_diffuse[]  = {0.0f, 0.0f, 0.0f, 1.0f};
//static GLfloat spot_light_specular[] = {0.0f, 0.0f, 0.0f, 1.0f};

int direction;

typedef struct button {
    int x;
    int y;
	int width;
	int height;
	std::string text;
} Button;

std::vector<Button> buttons;

int logoTexture = 0;

void addButton(int x, int y, int width, int height, std::string text)
{
	Button button;
	button.x = x;
	button.y = y;
	button.width = width;
	button.height = height;
	button.text = text;
	buttons.push_back(button);
}

// Print a text string on the screen at the current position.
void gl_print(const char * str)
{
    glPushMatrix();
	glPushAttrib( GL_COLOR_BUFFER_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT );

    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, textTexture);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
	glDisable(GL_LIGHTING);
    glListBase(textBase-32);
    glCallLists(strlen(str),GL_BYTE,str);
	
	glPopAttrib();
    glPopMatrix();
}


void clearButtons()
{
	buttons.clear();
}

void drawButtons()
{
	glDisable(GL_LIGHTING);
	static const float square[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,
    };
	glColor3f(1.f, 1.f, 1.f);

	for(int i=0; i<buttons.size(); i++)
	{
		glPushMatrix();
		glTranslatef(buttons[i].x, buttons[i].y,0);
		glPushMatrix();
		glScalef(buttons[i].width, buttons[i].height,1);
		glVertexPointer(3, GL_FLOAT, 0, square);
		glDrawArrays(GL_LINE_LOOP, 0, 4);
		glPopMatrix();
		glTranslatef(((buttons[i].width - (buttons[i].text.size() * 10)) / 2)- 2.5,(buttons[i].height - 16) / 2,0);
		gl_print(buttons[i].text.c_str());
		glPopMatrix();
	}
	glEnable(GL_LIGHTING);
}

std::string * detectButtonClick(int x, int y)
{
	for(int i=0; i<buttons.size(); i++)
	{
		if(x > buttons[i].x && x < (buttons[i].x + buttons[i].width) && (screen_height - y) > buttons[i].y && ( screen_height - y) < (buttons[i].y + buttons[i].height))
		{
			return &(buttons[i].text);
		}
	}
	return NULL;
}

// Initialise the graphics subsystem. This is pretty much boiler plate
// code with very little to worry about.
bool init_graphics()
{
    // Initialise SDL
    if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER| SDL_INIT_AUDIO) != 0) {
        // std::cerr << "Failed to initialise video" << std::endl << std::flush;
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    // Create the window
    sdl_window = SDL_CreateWindow("Puzzle Painter",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        screen_width, screen_height,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);
    if (sdl_window == NULL) {
        SDL_Quit();
        return false;
    }
    gl_context = SDL_GL_CreateContext(sdl_window);
    if (gl_context == NULL) {
        SDL_DestroyWindow(sdl_window);
        SDL_Quit();
        return false;
    }

    // Setup the viewport transform
    glViewport(0, 0, screen_width, screen_height);

    // Enable vertex arrays
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    // Texture coordinate arrays well need to be enabled _ONLY_ when using
    // texture coordinates from an array, and disabled afterwards.
    // glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    // Set the colour the screen will be when cleared - black
    glClearColor(0.0, 0.0, 0.0, 0.0);

    // Initialise the texture used for rendering text
    glGenTextures(1, &textTexture);
    glBindTexture(GL_TEXTURE_2D, textTexture);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glTexImage2D(GL_TEXTURE_2D, 0, texture_font_internalFormat,
                 texture_font_width, texture_font_height, 0,
                 texture_font_format, GL_UNSIGNED_BYTE, texture_font_pixels);
    if (glGetError() != 0) {
        return false;
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    textBase = glGenLists(256);
    float vertices[] = { 0, 0, 16, 0, 16, 16, 0, 16 };
    glVertexPointer(2, GL_FLOAT, 0, vertices);
    for(int loop=0; loop<256; loop++) {
        float cx=(float)(loop%16)/16.0f;      // X Position Of Current Character
        float cy=(float)(loop/16)/16.0f;      // Y Position Of Current Character

        float texcoords[] = { cx, 1-cy-0.0625f,
                              cx+0.0625f, 1-cy-0.0625f,
                              cx+0.0625f, 1-cy,
                              cx, 1-cy };

        glNewList(textBase+loop,GL_COMPILE);   // Start Building A List

        glTexCoordPointer(2, GL_FLOAT, 0, texcoords);
        glDrawArrays(GL_QUADS, 0, 4);

        glTranslated(10,0,0);                  // Move To The Right Of The Character
        glEndList();                           // Done Building The Display List
    }
    //glDisableClientState(GL_TEXTURE_COORD_ARRAY);

    
    SDL_Surface *image1;
    
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
    //glEnable(GL_LIGHT1);
    //glEnable(GL_LIGHT2);
	glShadeModel(GL_SMOOTH);
	glEnable(GL_NORMALIZE);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glMateriali(GL_FRONT, GL_SHININESS, 96);
	glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    if(Mix_OpenAudio(22050, AUDIO_S16, 2, 4096)) 
    {
        printf("Unable to open audio!\n");
        //exit(1);
    }
	logoTexture = Textures::load_texture("models/logo.jpg");
	basic_model = libmd3_file_load("models/man.md3");

    help = new std::vector<std::string>;
    std::string line = "Controls:";
    help->push_back(line);
    line = "";
    help->push_back(line);
    line = "In Game Mode:";
    help->push_back(line);
    line = "UP, DOWN, LEFT, RIGHT - move character";
    help->push_back(line);
    line = "mouse wheel - zoom in and out";
    help->push_back(line);
    line = "";
    help->push_back(line);
    line = "In map editor mode:";
    help->push_back(line);
    line = "mouse cursor - move around map";
    help->push_back(line);
    line = "mouse wheel - zoom in and out";
    help->push_back(line);
    line = "";
    help->push_back(line);
    line = "ESC exits the game";
    help->push_back(line);

    return true;
}

// Clear the grid state.
void clear()
{
    for(int i = 0; i < grid_width; ++i) {
        for(int j = 0; j < grid_height; ++j) {
            properties[i][j].block = false;
			properties[i][j].type = 0;
		}
    }
}


void Tokenize(const std::string& str, std::vector<std::string>& tokens, const std::string& delimiters = " ")
{
    // Skip delimiters at beginning.
    std::string::size_type lastPos = str.find_first_not_of(delimiters, 0);
    // Find first "non-delimiter".
    std::string::size_type pos = str.find_first_of(delimiters, lastPos);

    while (std::string::npos != pos || std::string::npos != lastPos)
    {
        // Found a token, add it to the vector.
        tokens.push_back(str.substr(lastPos, pos - lastPos));
        // Skip delimiters.  Note the "not_of"
        lastPos = str.find_first_not_of(delimiters, pos);
        // Find next "non-delimiter"
        pos = str.find_first_of(delimiters, lastPos);
    }
}

void loadLevel(char * filename)
{
    std::ifstream myfile (filename);
    std::string line;
    int row = grid_height - 1;
    bool firstline = true;
    if (myfile.is_open())
    {
        while (! myfile.eof() )
        {
            getline (myfile,line);
            std::vector<std::string> tokens;
            Tokenize(line, tokens,",");
            if(firstline)
            {
                // first line of file is the level header
                if(tokens.size() >= 4)
                {
                    levelName = tokens[0].c_str();
                    startx = atoi(tokens[1].c_str());
                    starty = atoi(tokens[2].c_str());
                    musicFile = tokens[3];
                }
                else
                {
                    // invalid header
                    levelName = "Level";
                    startx = 2;
                    starty = 2;
                    musicFile = "sounds/music1.wav";
                }


                firstline = false;
            }
            else
            {
                for(int i=0; i< tokens.size(); i++)
                {
                    if(tokens[i] != "")
                    {
                        Block * b = factory->getBlock(atoi(tokens[i].c_str()));
                        if(b != 0)
                        {
                            properties[i][row].block = true;
                            properties[i][row].type = b;
                        }
                    }
                }
                row--;
            }
            
        }
        myfile.close();
    }

}

void saveLevel(char * filename)
{
	std::ofstream myfile;
	myfile.open (filename);
	
	

	for(int i=grid_height-1; i>=0; i--)
	{
		std::string line;
		for(int j=0; j<grid_width; j++)
		{
			
			char buf[256];
			Block * b = properties[j][i].type;
			if(b != 0 && properties[j][i].block)
			{
				sprintf(buf,"%d",b->getId());
			}
			else
			{
				sprintf(buf,"%d",99);
			}
			line.append(buf);
			if(j != (grid_width-1))
			{
				line.append(",");
			}
		}
		myfile << line.c_str();
		line.clear();
		myfile << "\n";
    }
	myfile.close();

}

void setup()
{
    // Clear the block store
    clear();
    scoreCalculated = false;
    startTime = time(0);
    if(mode == GAME)
	{
		

		char buf[256];
		sprintf(buf,"levels/level%d.csv", level);
		loadLevel(buf);
		if(!SoundPlayer::musicPlaying())
		{
			SoundPlayer::playMusic(musicFile.c_str());
		}
	}


	xpos = 0;
	ypos = 0;
	if(mode == TOP)
	{
		zpos = 25;
	}
	else
	{
		zpos = -30;
	}

	pProperties.r = 1;
	pProperties.g = 1;
	pProperties.b = 1;
	pProperties.coins = 0;
	pProperties.alive = true;
	pProperties.goal = false;
	pProperties.x = startx;
	pProperties.y = starty;
}

void drawCharacter()
{
	glPushMatrix();
	glTranslatef(0.5,0.5,0);
	glScalef(0.015,0.015,0.015);
	glRotatef(direction,0,0,1);
	MD3Loader::draw_md3_file(basic_model);
	glPopMatrix();
}


void draw_grid()
{
    float horizontal_line_vertices[] = {
        0.f, 0.f, 0.f,
        grid_width, 0.f, 0.f,
    };
    float vertical_line_vertices[] = {
        0.f, 0.f, 0.f,
        0.f, grid_height, 0.f,
    };

    glColor3f(0.3, 0.3, 0.3);

    glRotatef(-90,1,0,0);

    // Move to the origin of the grid
    glTranslatef(-(float)grid_width/2.0f, -(float)grid_height/2.0f, 0.0f);
    // Store this position
    glPushMatrix();

    // Draw vertical lines
    glVertexPointer(3, GL_FLOAT, 0, vertical_line_vertices);
	glNormal3f(0, 0, 1);
    for (int i = 0; i <= grid_width; ++i) {
        glDrawArrays(GL_LINES, 0, 2);
        glTranslatef(1.0f, 0.0f, 0.0f);
    }

    // Reset to the origin
    glPopMatrix();
    glPushMatrix();

    // Draw horizontal lines
    glVertexPointer(3, GL_FLOAT, 0, horizontal_line_vertices);
    for (int j = 0; j <= grid_height; ++j) {
        glDrawArrays(GL_LINES, 0, 2);
        glTranslatef(0.0f, 1.0f, 0.0f);
    }
    

    // Reset to the origin
    glPopMatrix();
    glPushMatrix();

    // Draw blocks whereever one should be placed on the grid.
    for(int i = 0; i < grid_width; ++i) {
        for(int j = 0; j < grid_height; ++j) {
            if ((properties[i][j].block)) {
                (properties[i][j].type)->render();
            }
            glTranslatef(0.0f, 1.0f, 0.0f);
        }
        glTranslatef(1.0f, -grid_height, 0.0f);
    }

    glColor3f(1.0, 1.0, 1.0);
	glPopMatrix();

}

void camera_pos()
{
    // Set up the modelview
    glMatrixMode(GL_MODELVIEW);
    // Reset the camera
    glLoadIdentity();
    // Move the camera 20 units from the objects
    switch(camMode)
    {
        case TOP:
            glTranslatef(xpos, ypos, zpos);
            glRotatef(70, 1, 0, 0.0f);
            break;
        case LANDSCAPE:
			//gluLookAt(pProperties.x - (grid_width/2),10,  (pProperties.y - (grid_height/2)) -10, pProperties.x - (grid_width/2), 0, pProperties.y - (grid_height/2), 0, 1, 0);
			gluLookAt(2*(pProperties.x - (grid_width/2)),zpos,  -2*(pProperties.y - (grid_height/2)) +5, 2*(pProperties.x - (grid_width/2)), 0, -2*(pProperties.y - (grid_height/2)), 0, 1, 0);
             break;
        default:
            break;
    }

    //
}

void render_scene()
{
    


    
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Enable the depth test
    glEnable(GL_DEPTH_TEST);

	if(mode == MENU || mode == HELP)
	{
		return;
	}

    // Set the projection transform

	

	if(mode == GOAL || mode == GAMEOVER || mode == COMPLETE)
	{
		glDisable(GL_LIGHT0);
		//glDisable(GL_LIGHT1);
		//glDisable(GL_LIGHT2);
	}
	else
	{
		glEnable(GL_LIGHT0);
		//glEnable(GL_LIGHT1);
		//glEnable(GL_LIGHT2);
	}

		//GLfloat cam_light_position[] = {-xpos, -ypos, -zpos, 1.0f};
		//GLfloat cam_light_position[] = {0, 0, 0, 1.0f};
		//glLightfv(GL_LIGHT1, GL_POSITION, cam_light_position);
		//glLightfv(GL_LIGHT1, GL_AMBIENT,  cam_light_ambient);
		//glLightfv(GL_LIGHT1, GL_DIFFUSE,  cam_light_diffuse);
		//glLightfv(GL_LIGHT1, GL_SPECULAR, cam_light_specular);

		glLightfv(GL_LIGHT0, GL_POSITION, world_light_position);
		glLightfv(GL_LIGHT0, GL_AMBIENT,  world_light_ambient);
		glLightfv(GL_LIGHT0, GL_DIFFUSE,  world_light_diffuse);
		glLightfv(GL_LIGHT0, GL_SPECULAR, world_light_specular);

		//glLightfv(GL_LIGHT2, GL_POSITION, cam_light_position);
		//glLightfv(GL_LIGHT2, GL_AMBIENT,  spot_light_ambient);
		//glLightfv(GL_LIGHT2, GL_DIFFUSE,  spot_light_diffuse);
		//glLightfv(GL_LIGHT2, GL_SPECULAR, spot_light_specular);
		//glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, 20.0);
		//GLfloat spot_direction[] = { 0.0, 0.0, -1.0 };
		//glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, spot_direction);
		//glLightf(GL_LIGHT2, GL_SPOT_EXPONENT, 2.0);
	

    // Draw the scene
    glScalef(2.0,2.0,2.0);
    draw_grid();

    // Draw the user controlled block
    //glTranslatef(block_x + 0.5, block_y +0.5 , 0.f);
	glTranslatef(pProperties.x, pProperties.y , 0.f);
    //draw_unit_cube();
    glColor3f(pProperties.r,pProperties.g,pProperties.b);
    //draw_unit_cube(99);
	//draw_md3_file(basic_model);
	if(mode != EDITOR)
	{
		drawCharacter();
	}
    glColor3f(1,1,1);


}

void printVector(std::vector<std::string> * vector, int starty)
{
    char buf[256];

    for(int i=0; i< vector->size(); i++)
    {
        
        glPushMatrix();
	    glTranslatef((screen_width /2) - 150, screen_height/2 - starty, 0);
	    glColor3f(1.f, 1.f, 1.f);
	    //sprintf(buf, (*explanation)[i]->c_str());
	    gl_print((*vector)[i].c_str());
	    glPopMatrix();
        starty += 20;
        
    }
}

void printExplanation(int starty)
{
	if(explanation == 0)
	{
		return;
	}
    printVector(explanation,starty);
}

void drawLogo()
{

   glBindTexture(GL_TEXTURE_2D, logoTexture);
	glDisable(GL_LIGHTING);
   glEnable(GL_TEXTURE_2D);
   static const float bottom_vertices[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,
    };
   static const float texturePoints[] = {
        0.f,1.f, 0.f,
        1.f, 1.f, 0.f,
		1.f, 0.f, 0.f,
		 0.f, 0.f, 0.f,
        
    };

	glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
    glVertexPointer(3, GL_FLOAT, 0, bottom_vertices);
    glDrawArrays(GL_QUADS, 0, 4);
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_LIGHTING);
}


// Draw any text output and other screen oriented user interface
// If you want any kind of text or other information overlayed on top
// of the 3d view, put it here.
void render_interface()
{
    char buf[256];

    // Set the projection to a transform that allows us to use pixel
    // coordinates.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, screen_width, 0, screen_height, -800.0f, 800.0f);

    // Set up the modelview
    glMatrixMode(GL_MODELVIEW);
    // Reset the camera
    glLoadIdentity();

    // Disable the depth test, as its not useful when rendering text
    glDisable(GL_DEPTH_TEST);

    // Print the number of frames per second. This is essential performance
    // information when developing 3D graphics.

    // Use glTranslatef to go to the screen coordinates where we want the
    // text. The origin is the bottom left by default in OpenGL.
	glPushMatrix();
    glTranslatef(5.f, 5.f, 0);
    glColor3f(1.f, 1.f, 1.f);
    sprintf(buf, "FPS: %d", average_frames_per_second);
    gl_print(buf);
	glPopMatrix();

	if(mode == MENU)
	{
		glPushMatrix();
		glTranslatef(screen_width/2 - 200,screen_height - 100,0);
		glScalef(400,100,1);
		drawLogo();
		glPopMatrix();

		glPushMatrix();
		glTranslatef((screen_width /2) - 70, screen_height - 150, 0);
		glScalef(1.5,1.5,1.5);
		glColor3f(1.f, 1.f, 1.f);
		sprintf(buf, "Main Menu");
		gl_print(buf);
		glPopMatrix();

		if(level == 0)
		{
			addButton(screen_width/2 - (150/2),screen_height - 200,150,20,"Start Game");
		}
		else
		{
			addButton(screen_width/2 - (150/2),screen_height - 200,150,20,"Resume Game");
		}
		addButton(screen_width/2 - (150/2),screen_height - 230,150,20,"Level Editor");
		addButton(screen_width/2 - (150/2),screen_height - 260,150,20,"Help");
		addButton(screen_width/2 - (150/2),screen_height - 290,150,20,"Exit");

	}

    if(mode == GAME)
    {
        time_t now = time(0);
        int timetaken = now - startTime;

        glPushMatrix();
        glTranslatef(100.f, 5.f, 0);
        glColor3f(1.f, 1.f, 1.f);
        sprintf(buf, "Score: %d", score);
        gl_print(buf);
	    glPopMatrix();

        glPushMatrix();
        glTranslatef(300.f, 5.f, 0);
        glColor3f(1.f, 1.f, 1.f);
        sprintf(buf, "Time: %d", timetaken);
        gl_print(buf);
	    glPopMatrix();

		addButton(400,5,85,20,"Restart");
		addButton(490,5,100,20,"Main Menu");
    }

	if(mode == EDITOR)
    {
		addButton(400,5,85,20,"Save");
		addButton(490,5,100,20,"Main Menu");
    }

	if(mode == HELP)
	{
		glPushMatrix();
		glTranslatef((screen_width /2) - 40, screen_height - 80, 0);
		glScalef(2,2,2);
		glColor3f(1.f, 1.f, 1.f);
		sprintf(buf, "Help");
		gl_print(buf);
		glPopMatrix();

        printVector(help, -60);

		addButton(screen_width/2 - (100/2),30,100,20,"Main Menu");

		
	}

	if(mode == GAMEOVER)
	{
		glPushMatrix();
		glTranslatef((screen_width /2) - 100, screen_height/2, 0);
		glScalef(2,2,2);
		glColor3f(1.f, 1.f, 1.f);
		sprintf(buf, "Game Over");
		gl_print(buf);
		glPopMatrix();

        printExplanation(60);

		addButton(screen_width/2 - (85/2),30,85,20,"Restart");

		
	}

	if(mode == GOAL)
	{
		glPushMatrix();
		glTranslatef((screen_width /2) - 150, screen_height/2, 0);
		glScalef(2,2,2);
		glColor3f(1.f, 1.f, 1.f);
		sprintf(buf, "Level Complete");
		gl_print(buf);
		glPopMatrix();
		
        printExplanation(60);
		addButton(screen_width/2 - (110/2),30,110,20,"Next Level");
	}
	if(mode == COMPLETE)
	{
		glPushMatrix();
		glTranslatef((screen_width /2) - 150, screen_height/2, 0);
		glScalef(2,2,2);
		glColor3f(1.f, 1.f, 1.f);
		sprintf(buf, "Game Complete");
		gl_print(buf);
		glPopMatrix();
		glPushMatrix();
		glTranslatef((screen_width /2) - 200, (screen_height/2) - 30, 0);
		glColor3f(1.f, 1.f, 1.f);
		sprintf(buf, "Congratulations, you have completed the game");
		gl_print(buf);
		glPopMatrix();
        printExplanation(60);
		addButton(screen_width/2 - (100/2),30,100,20,"Main Menu");
	}
	drawButtons();
}

// Handle a mouse click. Call this function with the screen coordinates where
// the mouse was clicked, in OpenGL format with the origin in the bottom left.
// This function exactly mimics rendering a scene, and then detects which
// grid location of the scene were under the mouse pointer when the click
// occured.
void mouse_click(unsigned int x, unsigned int y, int button)
{
    GLuint selectBuf[512];
    GLfloat square_vertices[] = { 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,
                                  1.f, 1.f, 0.f, 0.f, 1.f, 0.f };

    // Put OpenGL into Selection mode rather than Render mode. This disables
    // rendering to the window.
    glSelectBuffer(512,selectBuf);
    glRenderMode(GL_SELECT);

    
    // This is just like setting up the projection for normal rendering
    // except we use gluPickMatrix to specify the portion of the screen
    // we are interested in - the 1 pixel square under the mouse pointer.
    {
        // Set the projection transform
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        GLint viewport[4];
        glGetIntegerv(GL_VIEWPORT,viewport);
        gluPickMatrix(x, y, 1, 1, viewport);
        gluPerspective(45, (float)screen_width/screen_height, 1.f, 100.f);

        // Set the camera position
        camera_pos();
    }

    // Each thing we render will have a numerical name that we must later use
    // to identify which thing we rendered was under the mouse pointer.
    // The names are pushed onto a stack, so a thing can have more than
    // one. We will just have one name per thing, so we start by pushing a
    // token name onto the stack.
    glInitNames();
    glPushName(0);

    // Here we will draw the grid exactly as it was drawn when rendering to
    // the screen, except we draw a quad on each square rather than just
    // drawing lines. If you want to detect clicking on other things, you
    // will need to modify the code here.
    glScalef(2.0,2.0,2.0);
    glRotatef(-90,1,0,0);
    glTranslatef(-(float)grid_width/2.0f, -(float)grid_height/2.0f, 0.0f);

    glVertexPointer(3, GL_FLOAT, 0, square_vertices);

    for(int i = 0; i < grid_width; ++i) {
        for(int j = 0; j < grid_height; ++j) {
            // Before we render each grid square, we specify the name by
            // loading it into the top of the name stack. The name
            // is derived from the coordinates of the square, so that later
            // when we get a name back, we can tell which square it corresponds
            // to.
            glLoadName(i + j * grid_width);
            glDrawArrays(GL_QUADS, 0, 4);
            glTranslatef(0.0f, 1.0f, 0.0f);
        }
        glTranslatef(1.0f, -grid_height, 0.0f);
    }

    // We have now finished with the name stack, so we empty it.
    glPopName();

    // Put OpenGL back into rendering mode. This has the side effect of
    // returning how many hits we got in the selection code above.
    int hits = glRenderMode(GL_RENDER);

    // std::cout << "Got " << hits << " hits" << std::endl << std::flush;

    // If we got no hits, the user clicked on empty space.
    if (hits == 0) {
        return;
    }

    // This code searches through the results buffer to find what hits we
    // got.

    // ptr points to the beginning of the results
    GLuint * ptr = &selectBuf[0];
    GLuint minDepth = UINT_MAX, noNames = 0;
    GLuint * namePtr = 0;
    for (int i = 0; i < hits; i++) {
        int names = *(ptr++);
        // std::cout << "{" << *ptr << "}";
        // Check if this hit is closer to the viewer than the last one we
        // processed. If this test passes, then this is the closest hit
        // so far, so we record the necessary details.
        if (*ptr < minDepth) {
            noNames = names;
            minDepth = *ptr;
            namePtr = ptr + 2;
        }
        ptr += (names + 2);
    }
    // Once this loop is complete, we have the details of the nearest hit
    // stored, which is the thing we rendered that was closest to the viewer
    // under the mouse pointer. This should be the thing the player was aiming
    // to click on when they clicked.

    // noNames = Number of names our hit has
    // namePtr = Pointer to list of names

    // Extract the X and Y coords of the clicked square from the hit name
    GLuint hitName = *namePtr;
    int hit_x = hitName % grid_width;
    int hit_y = hitName / grid_width;

    // Place or remove a block on the square the user clicked.
	if(mode == EDITOR)
	{

		if (hit_x < grid_width && hit_y < grid_height) {
			if(button == SDL_BUTTON_LEFT)
			{
				if(properties[hit_x][hit_y].block)
				{
					properties[hit_x][hit_y].block = false;
					properties[hit_x][hit_y].type = 0;
				}
				else
				{
					properties[hit_x][hit_y].block = true;
					properties[hit_x][hit_y].type = factory->getBlock(0);
				}
	            
			}
			else if(button == SDL_BUTTON_RIGHT && properties[hit_x][hit_y].block);
			{
				if(properties[hit_x][hit_y].type != 0)
				{
					Block * b;
					int i = 1;
					int j = 0;
					do
					{
						j = (properties[hit_x][hit_y].type->getId() + i) % 101;
						b = factory->getBlock(j);
						i++;
						
					}
					while(b==0);
					
					properties[hit_x][hit_y].type = b;
				}
				else
				{
					properties[hit_x][hit_y].type = factory->getBlock(0);
				}
			}
		}
	}
}

// This function is called every step_time milliseconds. In many games you
// will want to use this function to update the game state. For example in
// a Tetris game, this would be the place where the falling blocks were
// moved down the grid.
void step()
{
	if(mode == EDITOR)
	{
		return;
	}
	BlockProperties tickArray[grid_width][grid_height];
	for(int i = 0; i < grid_width; ++i) 
    {
        for(int j = 0; j < grid_height; ++j) 
        {
			tickArray[i][j] = properties[i][j];
		}
	}

    for(int i = 0; i < grid_width; ++i) 
    {
        for(int j = 0; j < grid_height; ++j) 
        {
            if ((tickArray[i][j].block == true))
            {
                tickArray[i][j].type->tick();
            }
        }
        
    }
}

void calculateScore()
{
    if(!scoreCalculated)
    {
        time_t now = time(0);
        int timetaken = now - startTime;
        char buf[256];
        explanation = new std::vector<std::string>;
        std::string line;
        sprintf(buf, "Time bonus: 100 - %d seconds * 1 = %d", timetaken, 100 - timetaken);
        line.assign(buf);
        explanation->push_back(line);  

        std::string line2;
        sprintf(buf, "Coin bonus: %d coins * 10 = %d", pProperties.coins, pProperties.coins * 10);
        line2.assign(buf);
        explanation->push_back(line2); 

        std::string line3;
        sprintf(buf, "Level complete: 100");
        line3.assign(buf);
        explanation->push_back(line3);

        std::string line4;
        sprintf(buf, "Total score for this level: %d", (100 - timetaken) + (pProperties.coins * 10) + 100 );
        line4.assign(buf);
        explanation->push_back(line4);

        score += 100 - timetaken;
        score += pProperties.coins * 10;
        score += 100;
        scoreCalculated = true;

        std::string line5;
        sprintf(buf, "Total score so far: %d", score );
        line5.assign(buf);
        explanation->push_back(line5);

    }
}

// The main program loop function. This does not return until the program
// has finished.
void loop()
{
    SDL_Event event;
    int elapsed_time = SDL_GetTicks();
    int last_step = elapsed_time;
    int frame_count = 0;



   

    // This is the main program loop. It will run until something sets
    // the flag to indicate we are done.
    while (!program_finished) {
        // Check for events
        switch(move)
        {
        case LEFT:
            xpos -= 0.1;
            break;
        case RIGHT:
            xpos += 0.1;
            break;
        case FORWARD:
            ypos -= 0.1;
            break;
        case BACK:
            ypos += 0.1;
            break;
        default:
            break;
        }
		std::string * result = NULL;

        while (SDL_PollEvent(&event)) {

			
            switch (event.type) {
                case SDL_QUIT:
                    // The user closed the window
                    program_finished = true;
                    break;
                case SDL_KEYDOWN:
                    // We have a keypress
                    if ( event.key.keysym.sym == SDLK_ESCAPE ) {
                        // quit
                        program_finished = true;
                    }
                    if ( event.key.keysym.sym == SDLK_UP ) {
						direction = 0;
                        if ((pProperties.y < (grid_height-1)) && !(properties[pProperties.x][pProperties.y + 1].block && properties[pProperties.x][pProperties.y + 1].type->collide()) && mode == GAME) {
                            ++pProperties.y;
							
                        }
                    }
                    if ( event.key.keysym.sym == SDLK_DOWN ) {
                        // Move block down
						direction = 180;
                        if ((pProperties.y > 0) && !(properties[pProperties.x][pProperties.y - 1].block && properties[pProperties.x][pProperties.y - 1].type->collide())&& mode == GAME) {
                            --pProperties.y;
							
                        }
                    }
                    if ( event.key.keysym.sym == SDLK_LEFT ) {
                        // Move block left
						direction = 90;
                        if ((pProperties.x > 0) && !(properties[pProperties.x - 1][pProperties.y].block && properties[pProperties.x - 1][pProperties.y].type->collide())&& mode == GAME) {
                            --pProperties.x;
							
                        }
                    }
                    if ( event.key.keysym.sym == SDLK_RIGHT ) {
                        // Move block right
						direction = 270;
                        if ((pProperties.x < (grid_width-1)) && !(properties[pProperties.x + 1][pProperties.y].block && properties[pProperties.x + 1][pProperties.y].type->collide())&& mode == GAME) {
                            ++pProperties.x;
							
                        }
                    }
                    if ( event.key.keysym.sym == SDLK_m ) {
                        camMode = (camMode + 1) % NUMMODES;
                    }
					if ( event.key.keysym.sym == SDLK_n ) {
                        if(mode == GOAL || mode == GAME)
						{
							if(level < (NUMLEVELS-1))
							{
								SoundPlayer::stopMusic();
								level ++;
								mode = GAME;
								setup();
							}
						}
							
					}

                    break;
                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
						result = detectButtonClick(event.button.x, event.button.y);
						if(result == NULL)
						{
							mouse_click(event.button.x,
                            screen_height - event.button.y,SDL_BUTTON_LEFT);
						}

                    }
                    if (event.button.button == SDL_BUTTON_RIGHT) {
                        mouse_click(event.button.x,
                                    screen_height - event.button.y,SDL_BUTTON_RIGHT);
                    }
                    break;
                case SDL_MOUSEWHEEL:
                    if (event.wheel.y > 0) {
                        zpos += 0.5;
                    } else if (event.wheel.y < 0 && (zpos > 1 || mode == EDITOR)) {
                        zpos -= 0.5;
                    }
                    break;
                case SDL_MOUSEMOTION:
                    if(event.button.x < BORDER)
                    {
                        move = RIGHT;
                    }
                    else if(event.button.x > screen_width - BORDER)
                    {
                        move = LEFT;
                    }
                    else if(event.button.y < 10)
                    {
                        move = FORWARD;
                    }
                    else if(event.button.y > screen_height - BORDER)
                    {
                        move = BACK;
                    }
                    else
                    {
                        move = NONE;
					}
                    break;
                default:
                  break;
            }

        }

		if(result != NULL && *result == "Next Level")
		{
			if(mode == GOAL || mode == GAME)
			{
				if(level < (NUMLEVELS-1))
				{
					level ++;
					mode = GAME;
					setup();
				}
			}
		}

		if(result != NULL && *result == "Restart")
		{
			if(mode == GAMEOVER || mode == GAME)
			{
				mode = GAME;
				setup();
			}
		}

		if(result != NULL && *result == "Main Menu")
		{
			mode = MENU;
		}

		if(result != NULL && (*result == "Start Game" || *result == "Resume Game") )
		{
			mode = GAME;
			camMode = LANDSCAPE;
			setup();
		}

		if(result != NULL && *result == "Level Editor")
		{
			mode = EDITOR;
			camMode = TOP;
			setup();
		}
		if(result != NULL && *result == "Exit")
		{
			program_finished = true;
		}
		if(result != NULL && *result == "Help")
		{
			mode = HELP;
		}

		if(result != NULL && *result == "Save")
		{
			char buf[256];
			sprintf(buf,"levels/level%d.csv",NUMLEVELS);
			saveLevel(buf);
		}

        ++frame_count;
		clearButtons();

        // Get the time and check if a complete time step has passed.
        // For step based games like Tetris, this is used to update the
        // the game state
        const int ticks = SDL_GetTicks();
        if ((ticks - last_step) > (step_time)) {
            last_step = ticks;
            average_frames_per_second = frame_count * 10;
            frame_count = 0;
            step();
        }

        // Calculate the time in seconds since the last frame
        // For a real time program this would be used to update the game state
        float delta = (ticks - elapsed_time) / 1000.0f;
        elapsed_time = ticks;

        // Update the rotation on the camera
        camera_rotation += delta;
        if (camera_rotation > (2 * M_PI)) {
            camera_rotation -= (2 * M_PI);
        }

		if(!pProperties.alive)
        {
            mode = GAMEOVER;
            SoundPlayer::stopMusic();
        }
		if(pProperties.goal && mode == GAME)
		{
			if(level == (NUMLEVELS -1))
			{
				mode = COMPLETE;
                calculateScore();
                SoundPlayer::stopMusic();
			}
			else
			{
				mode = GOAL;
                calculateScore();
                SoundPlayer::stopMusic();
			}
		}

        glViewport(0, 0, screen_width, screen_height);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45, (float)screen_width/screen_height, 1.f, 100.f);
        // Set up the modelview
        glMatrixMode(GL_MODELVIEW);
        // Reset the camera
        glLoadIdentity();
        // Set the camera position
        camera_pos();
        render_scene();
        render_interface();
        /**
        // Render the screen
        glViewport(screen_width - 50, 50, 50, 50);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 10, 0, 10, -800.0f, 800.0f);

        // Set up the modelview
        glMatrixMode(GL_MODELVIEW);
        // Reset the camera
        glLoadIdentity();

        render_scene();
        **/

        //glViewport(0, 0, screen_width, screen_height);




		
        SDL_GL_SwapWindow(sdl_window);
    }
}




PlayerProperties* getPlayerState()
{
    return &pProperties;
}

int main(int argc, char* argv[])
{
    // Initialise the graphics
    if (!init_graphics()) {
        return 1;
    }

    // Intialise the game state
    setup();

    

    // Run the game
    loop();
    Mix_CloseAudio();
    SDL_GL_DeleteContext(gl_context);
    SDL_DestroyWindow(sdl_window);
    return 0;
}

Position getPosition(Block * b)
{
    for(int i = 0; i < grid_width; ++i) 
    {
        for(int j = 0; j < grid_height; ++j) 
        {
            if ((properties[i][j].type == b))
            {
                Position p;
                p.x = i;
                p.y = j;
                return p;
            }
        }   
    }
}

bool blockAt(Position pos)
{
    return properties[pos.x][pos.y].block;
            
}

bool movePlayer(Position newPos)
{
	pProperties.x = newPos.x;
	pProperties.y = newPos.y;
	if((properties[newPos.x][newPos.y].block && properties[newPos.x][newPos.y].type->collide()) || newPos.x < 0 || newPos.y < 0 || newPos.x > (grid_width-1) || newPos.y > (grid_height - 1))
    {
        return false;
    }
	
	return true;

}


bool movePosition(Position oldPos, Position newPos)
{
    if(properties[newPos.x][newPos.y].block || newPos.x < 0 || newPos.y < 0 || newPos.x > (grid_width-1) || newPos.y > (grid_height - 1))
    {
        return false;
    }
    Block * b;
    b = properties[oldPos.x][oldPos.y].type;
    properties[oldPos.x][oldPos.y].type = 0;
    properties[oldPos.x][oldPos.y].block = false;
    properties[newPos.x][newPos.y].block = true;
    properties[newPos.x][newPos.y].type = b;
    return true;
        
}

void removeBlock(Position oldPos)
{
    properties[oldPos.x][oldPos.y].type = 0;
    properties[oldPos.x][oldPos.y].block = false;
}


#ifdef WIN32

int __stdcall WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    main();
}

#endif
