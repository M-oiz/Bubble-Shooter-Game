//============================================================================
// Name        : cookie-crush.cpp
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Cookie  Crush...
//============================================================================
#ifndef WORD_SHOOTER_CPP
#define WORD_SHOOTER_CPP

//#include <GL/gl.h>
//#include <GL/glut.h>
#include <iostream>
#include<string>
#include<cmath>
#include<fstream>
#include "util.h"
using namespace std;
#define MAX(A,B) ((A) > (B) ? (A):(B)) // defining single line functions....
#define MIN(A,B) ((A) < (B) ? (A):(B))
#define ABS(A) ((A) < (0) ? -(A):(A))
#define FPS 60

bool run = true;
int foundWordCount = 1;
int cellwidth = 60;
int cellheight = 60;
int availableposition;
int shooterno2;
int newball;
int i=0;
int shooter[10000] ;
int timeleft=150000;
int Trows =11;
int Tcolumns = 15;
string * dictionary;
int dictionarysize = 369646;
#define KEY_ESC 27 // A

// 20,30,30
const int bradius = 30; // ball radius in pixels...
const int tiles = 60;
int width = 930, height = 660;
int byoffset = bradius;
bool over=false;
int nxcells = (width - bradius) / (2 * bradius);
int nycells = (height - byoffset /*- bradius*/) / (2 * bradius);
int nfrows = 2; // initially number of full rows //
float score = 0;
int board[11][15]; // 2D-arrays for holding the data...
int bwidth = 130;
int bheight = 10;
int bsx, bsy;
const int nalphabets = 26;
enum alphabets {
	AL_A, AL_B, AL_C, AL_D, AL_E, AL_F, AL_G, AL_H, AL_I, AL_J, AL_K, AL_L, AL_M, AL_N, AL_O, AL_P, AL_Q, AL_R, AL_S, AL_T, AL_U, AL_W, AL_X, AL_y, AL_Z
};

GLuint texture[nalphabets];
GLuint tid[nalphabets];
string tnames[] = { "a.bmp", "b.bmp", "c.bmp", "d.bmp", "e.bmp", "f.bmp", "g.bmp", "h.bmp", "i.bmp", "j.bmp",
"k.bmp", "l.bmp", "m.bmp", "n.bmp", "o.bmp", "p.bmp", "q.bmp", "r.bmp", "s.bmp", "t.bmp", "u.bmp", "v.bmp", "w.bmp",
"x.bmp", "y.bmp", "z.bmp" };
GLuint mtid[nalphabets];
int awidth = 60, aheight = 60; // 60x60 pixels cookies...
bool isMoving=false;
int shooterx=width/2;
int shootery=8;
float spx;
float spy;

//USED THIS CODE FOR WRITING THE IMAGES TO .bin FILE
void RegisterTextures_Write()
//Function is used to load the textures from the
// files and display
{
	// allocate a texture name
	glGenTextures(nalphabets, tid);
	vector<unsigned char> data;
	ofstream ofile("image-data.bin", ios::binary | ios::out);
	// now load each cookies data...

	for (int i = 0; i < nalphabets; ++i) {

		// Read current cookie

		ReadImage(tnames[i], data);
		if (i == 0) {
			int length = data.size();
			ofile.write((char*)&length, sizeof(int));
		}
		ofile.write((char*)&data[0], sizeof(char) * data.size());

		mtid[i] = tid[i];
		// select our current texture
		glBindTexture(GL_TEXTURE_2D, tid[i]);

		// select modulate to mix texture with color for shading
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

		// when texture area is small, bilinear filter the closest MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
			GL_LINEAR_MIPMAP_NEAREST);
		// when texture area is large, bilinear filter the first MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// if wrap is true, the texture wraps over at the edges (repeat)
		//       ... false, the texture ends at the edges (clamp)
		bool wrap = true;
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
			wrap ? GL_REPEAT : GL_CLAMP);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
			wrap ? GL_REPEAT : GL_CLAMP);

		// build our texture MIP maps
		gluBuild2DMipmaps(GL_TEXTURE_2D, 3, awidth, aheight, GL_RGB,
			GL_UNSIGNED_BYTE, &data[0]);
	}
	ofile.close();

}
void RegisterTextures()
/*Function is used to load the textures from the
* files and display*/
{
	// allocate a texture name
	glGenTextures(nalphabets, tid);

	vector<unsigned char> data;
	ifstream ifile("image-data.bin", ios::binary | ios::in);

	if (!ifile) {
		cout << " Couldn't Read the Image Data file ";
		//exit(-1);
	}
	// now load each cookies data...
	int length;
	ifile.read((char*)&length, sizeof(int));
	data.resize(length, 0);
	for (int i = 0; i < nalphabets; ++i) {
		// Read current cookie
		//ReadImage(tnames[i], data);
		/*if (i == 0) {
		int length = data.size();
		ofile.write((char*) &length, sizeof(int));
		}*/
		ifile.read((char*)&data[0], sizeof(char)* length);

		mtid[i] = tid[i];
		// select our current texture
		glBindTexture(GL_TEXTURE_2D, tid[i]);

		// select modulate to mix texture with color for shading
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

		// when texture area is small, bilinear filter the closest MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
			GL_LINEAR_MIPMAP_NEAREST);
		// when texture area is large, bilinear filter the first MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// if wrap is true, the texture wraps over at the edges (repeat)
		//       ... false, the texture ends at the edges (clamp)
		bool wrap = true;
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
			wrap ? GL_REPEAT : GL_CLAMP);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
			wrap ? GL_REPEAT : GL_CLAMP);

		// build our texture MIP maps
		gluBuild2DMipmaps(GL_TEXTURE_2D, 3, awidth, aheight, GL_RGB,
			GL_UNSIGNED_BYTE, &data[0]);
	}
	ifile.close();
}
void DrawAlphabet(const alphabets &cname, int sx, int sy, int cwidth = 60,
	int cheight = 60)
	/*Draws a specfic cookie at given position coordinate
	* sx = position of x-axis from left-bottom
	* sy = position of y-axis from left-bottom
	* cwidth= width of displayed cookie in pixels
	* cheight= height of displayed cookiei pixels.
	* */
{
	float fwidth = (float)cwidth / width * 2, fheight = (float)cheight
		/ height * 2;
	float fx = (float)sx / width * 2 - 1, fy = (float)sy / height * 2 - 1;

	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, mtid[cname]);
	glBegin(GL_QUADS);
	glTexCoord2d(0.0, 0.0);
	glVertex2d(fx, fy);
	glTexCoord2d(1.0, 0.0);
	glVertex2d(fx + fwidth, fy);
	glTexCoord2d(1.0, 1.0);
	glVertex2d(fx + fwidth, fy + fheight);
	glTexCoord2d(0.0, 1.0);
	glVertex2d(fx, fy + fheight);
	glEnd();

	glColor4f(0.7, 0.8, 0.8, 0);

	//	glBindTexture(GL_TEXTURE_2D, 0);

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	//glutSwapBuffers();
}
int GetAlphabet() {
	return GetRandInRange(1, 26);
}

void Pixels2Cell(int px, int py, int & cx, int &cy) {

cx = px / cellwidth;
cy = py / cellheight;
}
void Cell2Pixels(int cx, int cy, int & px, int &py)
{

px = cx * cellwidth;
py = cy * cellheight;
}
void DrawShooter(int sx, int sy, int cwidth = 60, int cheight = 60)

{
	float fwidth = (float)cwidth / width * 2, fheight = (float)cheight
		/ height * 2;
	float fx = (float)sx / width * 2 - 1, fy = (float)sy / height * 2 - 1;

	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, -1);
	glBegin(GL_QUADS);
	glTexCoord2d(0.0, 0.0);
	glVertex2d(fx, fy);
	glTexCoord2d(1.0, 0.0);
	glVertex2d(fx + fwidth, fy);
	glTexCoord2d(1.0, 1.0);
	glVertex2d(fx + fwidth, fy + fheight);
	glTexCoord2d(0.0, 1.0);
	glVertex2d(fx, fy + fheight);
	glEnd();

	glColor4f(0.7, 0.8, 0.8, 0);

	//	glBindTexture(GL_TEXTURE_2D, 0);

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	//glutSwapBuffers();
}



/*
* Main Canvas drawing function.
* */

// handling manually these random alphabets






void DisplayFunction() {
	// set the background color using function glClearColor.
	// to change the background play with the red, green and blue values below.
	// Note that r, g and b values must be in the range [0,1] where 0 means dim red and 1 means pure red and so on.
	//#if 0
	glClearColor(0.7/*Red Component*/, 0.8/*Green Component*/,
		0.8/*Blue Component*/, 0/*Alpha component*/); // Red==Green==Blue==1 --> White Colour
	glClear(GL_COLOR_BUFFER_BIT); //Update the colors
	//write your drawing commands here or call your drawing functions...
	if(timeleft>0){
	

	
	DrawAlphabet((alphabets)shooter[i], width/2, 8, awidth, aheight);
	
	
	if(isMoving){
	DrawAlphabet((alphabets)shooter[i], shooterx, shootery, awidth, aheight);
	}
	
for(int i = 0 ; i <Trows;i++)
	{
for(int j = 0; j< Tcolumns;j++)
	{
int x = 10 + j * tiles;
int y = 550 - i * tiles;   
if(board[i][j]!=-1){ 
DrawAlphabet((alphabets)board[i][j], x, y, awidth, aheight);}
    }
}

DrawAlphabet((alphabets)shooterno2, 830, 8, awidth, aheight);
if(shooterx!=(width/2)&& shootery!=8)
	{
DrawAlphabet((alphabets)shooterno2, width/2, 8, awidth, aheight);
DrawAlphabet((alphabets)newball, 830, 8, awidth, aheight);
	}
	
	
         
          
    DrawString(40, height - 20, width, height + 5, "Abdul Moiz  24I-0062", colors[DARK_GREEN]);  
	DrawString(width/2 +250, height - 20, width, height + 5, "Score " + Num2Str(score), colors[PURPLE]);
	DrawString(width / 2 - 30, height - 25, width, height,
		"Time Left:" + Num2Str(timeleft/1000) + " secs", colors[RED]);

	// #----------------- Write your code till here ----------------------------#
	//DO NOT MODIFY THESE LINES
	DrawShooter((width / 2) - 35, 0, bwidth, bheight);
	}
	else{
	DrawString(width / 2 , height -330, width, height,"GAME OVER  :((",colors[RED]);
	
	}
	glutSwapBuffers();
	//DO NOT MODIFY THESE LINES..
}


/* Function sets canvas size (drawing area) in pixels...
*  that is what dimensions (x and y) your game will have
*  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
* */
void SetCanvasSize(int width, int height) {
	/*glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.*/
}

/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
* is pressed from the keyboard
*
* You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
*
* This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
* program coordinates of mouse pointer when key was pressed.
*
* */


void NonPrintableKeys(int key, int x, int y) {
	if (key == GLUT_KEY_LEFT /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/) {
		// what to do when left key is pressed...

	}
	else if (key == GLUT_KEY_RIGHT /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/) {

	}
	else if (key == GLUT_KEY_UP/*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/) {
	}
	else if (key == GLUT_KEY_DOWN/*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/) {
	}

	/* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
	* this function*/
	/*
	glutPostRedisplay();
	*/
}
/*This function is called (automatically) whenever your mouse moves witin inside the game window
*
* You will have to add the necessary code here for finding the direction of shooting
*
* This function has two arguments: x & y that tells the coordinate of current position of move mouse
*
* */

void MouseMoved(int x, int y) {
	//If mouse pressed then check than swap the balls and if after swaping balls dont brust then reswap the balls

}

/*This function is called (automatically) whenever your mouse button is clicked witin inside the game window
*
* You will have to add the necessary code here for shooting, etc.
*
* This function has four arguments: button (Left, Middle or Right), state (button is pressed or released),
* x & y that tells the coordinate of current position of move mouse
*
* */

void MouseClicked(int button, int state, int x, int y) {

	 if (button == GLUT_LEFT_BUTTON && state == GLUT_UP )  // dealing only with left button
	{
		
if(!isMoving){
float delx , dely , distance  , speed ;
 dely = (height - y)- shootery;
 distance = sqrt(delx * delx + dely * dely);
delx = x - shooterx;
dely = ( height - y) -shootery;
 speed = 8;
spx = (delx / distance) *speed;
spy= (dely / distance) * speed;
isMoving = true;}
}	   
         
	
	else if (button == GLUT_RIGHT_BUTTON  && state== GLUT_UP && shooterx==width/2 && shootery==8) // dealing with right button
	
	{
    int temp=shooter[i];
    shooter[i]=shooterno2;
    shooterno2=temp;
	}
	
	glutPostRedisplay();
}
/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
* is pressed from the keyboard
* This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
* program coordinates of mouse pointer when key was pressed.
* */
void PrintableKeys(unsigned char key, int x, int y) {
	if (key == KEY_ESC/* Escape key ASCII*/) {
		exit(1); // exit the program when escape key is pressed.
		
	}
}

/*
* This function is called after every 1000.0/FPS milliseconds
* (FPS is defined on in the beginning).
* You can use this function to animate objects and control the
* speed of different moving objects by varying the constant FPS.
*
* */


void Timer(int m) {
    if (isMoving) {
	
        shooterx += spx;
        shootery += spy;

        // rebound horizontally
if (shooterx < 0 || shooterx > width - 50) {
            spx = -spx;
        }
        // rebound vertically
if (shootery < 0 || shootery > height - 65) {
            spy = -spy;
        }

        int row = (545 - shootery) / tiles;
        int col = shooterx / tiles;

        bool positionFound = false;        
if (board[row][col] != -1) {

if (board[row + 1][col] == -1) {
        availableposition = 1;
        positionFound = true;
            }
            
            // Check if the shooter is towards the right side and there is space to the left
if (!positionFound && col > Tcolumns / 2 && board[row][col - 1] == -1) {
                availableposition = 4;
                positionFound = true;
            }
            // Now check if there's space to the right or left
if (!positionFound) {
    if (col + 1 < Tcolumns && board[row][col + 1] == -1) {
                    availableposition = 2;
                    positionFound = true;
                }
            }
            // If no position was found, check the left side
if (!positionFound && col - 1 >= 0 && board[row][col - 1] == -1) {
                availableposition = 3;
                positionFound = true;
            }
            // Performing the action based on checkingposition value
if (positionFound) {
    switch (availableposition) {
    case 1:
             board[++row][col] = shooter[i];
            break;
    case 2:
        board[++row][++col] = shooter[i];
            break;
    case 3:
            board[++row][--col] = shooter[i];
                        break;
    case 4:
        board[++row][--col] = shooter[i];
        break;
    default:
    break;
                }
                // Stop the shooter, reset position, and move to the next one
                isMoving = false;
                i++;
                shooterx = width / 2;
                shootery = 8;
            }
        }
    }
	
    // Adjusting time left
    timeleft -= 1000 / FPS;
    glutPostRedisplay();
    glutTimerFunc(1000.0 / FPS, Timer, 0);
}
/*
* our gateway main function
* */
void processWord(string word, int length, int r, int c) {
if (binary_search(dictionary, dictionary + dictionarysize, word)) {
if (foundWordCount <= 4) {
    score += length;

            // Replace bubbles with new ones
for (int index = 0; index < length; index++) {
    board[r][c] = GetAlphabet(); 
    c++;
}
run = false;   
foundWordCount++;
        }
    }
}
                       //For two rows to pop and replace if any word form given file forms
void checkBoard(int timerValue) {
for (int currentRow = 0; currentRow < Trows; currentRow++) {              //ignoring the epty rows
    bool hasLetters = false;                      
for (int currentCol = 0; currentCol < Tcolumns; currentCol++) {
if (board[currentRow][currentCol] != -1) {
    hasLetters = true;
break;
}
    }
if (!hasLetters) continue;

        // Check for valid words of lengths from 14 to 2
for (int wordLength = min(14, Tcolumns); wordLength >= 2; --wordLength) {
	for (int startCol = 0; startCol <= Tcolumns - wordLength; ++startCol) {
    string formedWord = "";

    int charIndex = 0;
for (charIndex = 0; charIndex < wordLength; ++charIndex) {
    if (board[currentRow][startCol + charIndex] == -1) break;
formedWord += char(board[currentRow][startCol + charIndex] + 97); // Convert to character
                }

if (charIndex == wordLength) { // If a complete word is formed
    processWord(formedWord, wordLength, currentRow, startCol);
}
    }
        }
    }
}
int main(int argc, char*argv[]) {
	InitRandomizer(); // seed the random number generator...
	system("aplay back-music.wav &");
	//Dictionary for matching the words. It contains the 370099 words.
	dictionary = new string[dictionarysize]; 
	ReadWords("words_alpha.txt", dictionary); // dictionary is an array of strings
	//print first 5 words from the dictionary
	for(int i=0; i < 5; ++i)
		cout<< " word "<< i << " =" << dictionary[i] <<endl;

	//Write your code here for filling the canvas with different Alphabets. You can use the Getalphabet function for getting the random alphabets
for( int i=0; i <Trows; i++){
for(int j=0; j < Tcolumns; j++){
board[i][j]=GetAlphabet();
}
}
for( int t=2; t<11;t++){
for( int v=0; v<15;v++){
board[t][v]=-1;
}
}
	
	
	
for(int l = 0; l<100;l++){
        shooter[l]=GetAlphabet();
		}

shooterno2= GetAlphabet();
newball= GetAlphabet();	
    
	glutInit(&argc, argv); // initialize the graphics library...
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
	glutInitWindowPosition(50, 50); // set the initial position of our window
	glutInitWindowSize(width, height); // set the size of our window
	glutCreateWindow("ITCs Word Shooter"); // set the title of our game window
	//SetCanvasSize(width, height); // set the number of pixels...

	// Register your functions to the library,
	// you are telling the library names of function to call for different tasks.
	RegisterTextures();
	glutDisplayFunc(DisplayFunction); // tell library which function to call for drawing Canvas.





	glutTimerFunc(2000, checkBoard, 0);


	glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
	glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
	glutMouseFunc(MouseClicked);
	glutPassiveMotionFunc(MouseMoved); // Mouse

	glutTimerFunc(1000.0/FPS, Timer, 0);

	//// now handle the control to library and it will call our registered functions when
	//// it deems necessary...

	glutMainLoop();
	//      system("killall aplay");
//To end music kiun nahi ho rha pata nahi

  
	return 1;
}
#endif /* */