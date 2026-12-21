#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
//#pragma comment(lib, "GL\\glut32.lib")
#include <math.h>
const double PI = 3.14159265358979;

CGLRenderer::CGLRenderer(void)
{
	m_hrc = NULL;
	m_bNormals = false;
	for (int i = 0; i < 3; i++) m_bLight[i] = true;

	m_yaw = 0.0f; m_pitch = 6.0f; m_dist = 18.0f;
}

CGLRenderer::~CGLRenderer(void)
{
}

bool CGLRenderer::CreateGLContext(CDC* pDC)
{
	PIXELFORMATDESCRIPTOR pfd ;
   	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
   	pfd.nSize  = sizeof(PIXELFORMATDESCRIPTOR);
   	pfd.nVersion   = 1; 
   	pfd.dwFlags    = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;   
   	pfd.iPixelType = PFD_TYPE_RGBA; 
   	pfd.cColorBits = 32;
   	pfd.cDepthBits = 24; 
   	pfd.iLayerType = PFD_MAIN_PLANE;
	
	int nPixelFormat = ChoosePixelFormat(pDC->m_hDC, &pfd);
	
	if (nPixelFormat == 0) return false; 

	BOOL bResult = SetPixelFormat (pDC->m_hDC, nPixelFormat, &pfd);
  	
	if (!bResult) return false; 

   	m_hrc = wglCreateContext(pDC->m_hDC); 

	if (!m_hrc) return false; 

	return true;	
}

void CGLRenderer::PrepareScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	glShadeModel(GL_SMOOTH);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	double ry = m_yaw * PI / 180.0, rp = m_pitch * PI / 180.0;
	gluLookAt(m_dist * cos(rp) * sin(ry),
		9.0 + m_dist * sin(rp),
		m_dist * cos(rp) * cos(ry),
		0, 9, 0,
		0, 1, 0);

	SetupLights();

	DrawRoom();
	DrawPedestal();
	DrawVase(m_bNormals);

	// kuglice na pozicijama pozicionih svetala
	float lp[3][3] = { { 5,9,0 },{ -5,9,0 },{ 0,19,0 } };   // iste pozicije kao u SetupLights
	float lc[3][3] = { { 1,0,1 },{ 1,0,0 },{ 0,0,1 } };     // boje svetala

	glDisable(GL_LIGHTING);
	GLUquadric* q = gluNewQuadric();
	for (int i = 0; i < 3; i++)
	{
		if (!m_bLight[i]) continue;   // ugašeno svetlo nema kuglicu
		glColor3f(lc[i][0], lc[i][1], lc[i][2]);
		glPushMatrix();
		glTranslatef(lp[i][0], lp[i][1], lp[i][2]);
		gluSphere(q, 0.3, 16, 16);
		glPopMatrix();
	}
	gluDeleteQuadric(q);
	glEnable(GL_LIGHTING);

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::Reshape(CDC *pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(50.0, (double)w / (double)h, 0.1, 100.0);
	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	// ... 
	wglMakeCurrent(NULL,NULL); 
	if(m_hrc) 
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

void CGLRenderer::SetupLights()
{
	// globalno ambijentalno 0.3=svaka povrsina dovija ar 30% svoje boje (i u senci)
	float amb[4] = { 0.3f, 0.3f, 0.3f, 1.0f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);

	//direkciono ; w= 0,  dolazi sa leve i desne strane odozgo
	float dpos[4] = { -0.5f, 1.0f, 0.5f, 0.0f }; //pravac ka svetlu;  svetlo je levo,gore,ispred scene; npr desni zid posto je normala -x dobija svetlo
	float ddif[4] = { 0.6f, 0.6f, 0.6f, 1.0f };
	glEnable(GL_LIGHT0);
	glLightfv(GL_LIGHT0, GL_POSITION, dpos);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, ddif);

	// 3 poziciona svetla: w = 1, znaci da je tacka
	float pos[3][4] = {
	{ 5.0f,  9.0f, 0.0f, 1.0f },   // 1: ljubičasto, desno od vaze -> levi zid
	{ -5.0f,  9.0f, 0.0f, 1.0f },   // 2: crveno, levo od vaze -> desni zid
	{ 0.0f, 19.0f, 0.0f, 1.0f }    // 3: plavo -> iznad visoko
	};
	float dir[3][3] = { { -1,0,0 },{ 1,0,0 },{ 0,-1,0 } }; //pravac u kome svetlo gleda { -x, x, -y }
	float col[3][4] = {  //boje(rgb) + alfa(1)
		{ 1, 0, 1, 1 },
		{ 1, 0, 0, 1 },
		{ 0, 0, 1, 1 }
	};

	for (int i = 0; i < 3; i++)
	{
		GLenum id = GL_LIGHT1 + i; //svetlo broj i
		if (!m_bLight[i]) { glDisable(id); continue; } //ugaseno
		glEnable(id); //upaljeno
		glLightfv(id, GL_POSITION, pos[i]);
		glLightfv(id, GL_SPOT_DIRECTION, dir[i]); //osa kupe (oblik koje svetlo baca)
		glLightf(id, GL_SPOT_CUTOFF, 30.0f); //polovina ugla kUPE -> cela  kupa je 60 siroka
		glLightfv(id, GL_DIFFUSE, col[i]);
		glLightfv(id, GL_SPECULAR, col[i]);
	}
}
//boja svetla se mesa sa bojom materijala: boja_svetla x boja_materijala x intenzitet

void CGLRenderer::DrawWall(float size, int n)
{
	//zid u XY ravni, centar u 0,0,0 normala +Z, podeljen na nxn kvadrata
	float s = size / n; //stranica jednog kvadrata
	glNormal3f(0, 0, 1);
	glBegin(GL_QUADS);
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
		{
			//x,y je donji levi ugao
			float x = -size / 2 + i * s; //npr za size=20 x pocetno je -10-> centar u 000, -> -10 do 10 se prostire
			float y = -size / 2 + j * s;
			glVertex3f(x, y, 0); //donji levi
			glVertex3f(x + s, y, 0); //donji desni
			glVertex3f(x + s, y + s, 0);  //gornji desni
			glVertex3f(x, y + s, 0); //gornji levi
		}
	glEnd();
}


void CGLRenderer::DrawRoom()
{
	//soba je x,z u [-10,10], y u [0,20]; prednji zid koji je ka kameri se ne crta
	const float S = 20.0f;
	const int N = 50;
	glColor3f(0.8f, 0.8f, 0.8f);

	glPushMatrix();   // zadnji zid
	glTranslatef(0, 10, -10);
	DrawWall(S, N);
	glPopMatrix();

	glPushMatrix();   // levi zid (normala +X)
	glTranslatef(-10, 10, 0);
	glRotatef(90, 0, 1, 0);
	DrawWall(S, N);
	glPopMatrix();

	glPushMatrix();   // desni zid (normala -X)
	glTranslatef(10, 10, 0);
	glRotatef(-90, 0, 1, 0);
	DrawWall(S, N);
	glPopMatrix();

	glPushMatrix();   // pod (normala +Y)
	glRotatef(-90, 1, 0, 0);
	glTranslatef(0, 0, 0);
	DrawWall(S, N);
	glPopMatrix();

	glPushMatrix();   // plafon (normala -Y)
	glTranslatef(0, 20, 0);
	glRotatef(90, 1, 0, 0);
	DrawWall(S, N);
	glPopMatrix();
}

//postolje - kutija sa 6 strana
void CGLRenderer::DrawBox(float w, float h, float d)
{
	float x = w / 2, y = h / 2, z = d / 2;

	glBegin(GL_QUADS); //svaka grupa od 4 temena ce biti jedan cetvorougao

	// prednja
	glNormal3f(0, 0, 1);
	glVertex3f(-x, -y, z); glVertex3f(x, -y, z); glVertex3f(x, y, z); glVertex3f(-x, y, z);
	// zadnja
	glNormal3f(0, 0, -1);
	glVertex3f(x, -y, -z); glVertex3f(-x, -y, -z); glVertex3f(-x, y, -z); glVertex3f(x, y, -z);
	// desna
	glNormal3f(1, 0, 0);
	glVertex3f(x, -y, z); glVertex3f(x, -y, -z); glVertex3f(x, y, -z); glVertex3f(x, y, z);
	// leva
	glNormal3f(-1, 0, 0);
	glVertex3f(-x, -y, -z); glVertex3f(-x, -y, z); glVertex3f(-x, y, z); glVertex3f(-x, y, -z);
	// donja
	glNormal3f(0, -1, 0);
	glVertex3f(-x, -y, -z); glVertex3f(x, -y, -z); glVertex3f(x, -y, z); glVertex3f(-x, -y, z);

	// gornja strana kao grid (da spot svetlo napravi krug)
	const int N = 20;
	float sx = w / N, sz = d / N;
	glNormal3f(0, 1, 0);
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
		{
			float x0 = -x + i * sx, z0 = -z + j * sz;
			glVertex3f(x0,      y, z0 + sz);
			glVertex3f(x0 + sx, y, z0 + sz);
			glVertex3f(x0 + sx, y, z0);
			glVertex3f(x0,      y, z0);
		}

	glEnd();
}

void CGLRenderer::DrawPedestal()
{
	glColor3f(0.6f, 0.6f, 0.6f);
	GLUquadric* q = gluNewQuadric();
	gluQuadricNormals(q, GLU_SMOOTH);

	// polusfera (gornja polovina sfere, poluprečnik 3)
	GLdouble eq[4] = { 0, 1, 0, 0 }; //odseca donju polovinu
	glClipPlane(GL_CLIP_PLANE0, eq);
	glEnable(GL_CLIP_PLANE0);
	gluSphere(q, 3.0, 32, 16);
	glDisable(GL_CLIP_PLANE0);

	// valjak od y=1.5 do y=5
	glPushMatrix();
	glTranslatef(0, 2.5f, 0);
	glRotatef(-90, 1, 0, 0); //crta duz z+ ose, pa rotate okrece tu osu u +y gore
	gluCylinder(q, 1.0, 1.0, 3.5, 32, 4);
	glPopMatrix();

	// kutija od y=5 do y=6
	glPushMatrix();
	glTranslatef(0, 5.5f, 0);
	DrawBox(8, 1, 8);
	glPopMatrix();

	gluDeleteQuadric(q);
}

//vaza
// normala bočne površi zarubljene kupe (Y gore): (h*cos a, r1-r2, h*sin a)
static void VaseNormal(float r1, float r2, float h, double a,
	float& nx, float& ny, float& nz)
{
	nx = h * (float)cos(a);
	ny = r1 - r2;
	nz = h * (float)sin(a);
	float l = sqrtf(nx * nx + ny * ny + nz * nz);
	nx /= l; ny /= l; nz /= l;
}

void CGLRenderer::DrawVase(bool bNormals)
{
	// 15 poluprečnika => 14 slojeva
	const float R[15] = { 1.95f, 1.5f, 1.0f, 1.0f, 1.0f, 1.5f, 1.05f, 1.6f, 2.2f, 1.7f, 1.3f, 1.7f, 1.25f, 1.7f, 2.3f };
	const float H = 0.6f;        // visina jednog sloja
	const float Y0 = 6.0f;       // vaza stoji na kutiji
	const int SL = 32; //svaki sloj je quad strip: svaki dodati par daje novi cetvorougao

	for (int i = 0; i < 14; i++)
	{
		if (i % 2 == 0) glColor3f(0.0f, 1.0f, 1.0f);   // boja 2
		else            glColor3f(1.0f, 0.0f, 1.0f);   // boja 1

		float y1 = Y0 + i * H, y2 = y1 + H;
		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= SL; j++)
		{
			double a = 2 * PI * j / SL;
			float nx, ny, nz;
			VaseNormal(R[i], R[i + 1], H, a, nx, ny, nz);
			glNormal3f(nx, ny, nz);
			glVertex3f(R[i] * (float)cos(a), y1, R[i] * (float)sin(a));
			glVertex3f(R[i + 1] * (float)cos(a), y2, R[i + 1] * (float)sin(a));
		}
		glEnd();
	}

	if (!bNormals) return;

	glDisable(GL_LIGHTING);
	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_LINES);
	for (int i = 0; i < 14; i++)
	{
		float y1 = Y0 + i * H, y2 = y1 + H;
		for (int j = 0; j < SL; j++)
		{
			double a = 2 * PI * j / SL;
			float nx, ny, nz;
			VaseNormal(R[i], R[i + 1], H, a, nx, ny, nz);
			float L = 0.5f;   // dužina linije normale

			float px = R[i] * (float)cos(a), pz = R[i] * (float)sin(a);
			glVertex3f(px, y1, pz);
			glVertex3f(px + nx * L, y1 + ny * L, pz + nz * L);

			px = R[i + 1] * (float)cos(a); pz = R[i + 1] * (float)sin(a);
			glVertex3f(px, y2, pz);
			glVertex3f(px + nx * L, y2 + ny * L, pz + nz * L);
		}
	}
	glEnd();
	glEnable(GL_LIGHTING);
}