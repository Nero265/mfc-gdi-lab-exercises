#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
//#pragma comment(lib, "GL\\glut32.lib")

CGLRenderer::CGLRenderer(void)
{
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
	glClearColor(0.5f, 0.75f, 1.0f, 1.0f);
	glEnable(GL_DEPTH_TEST); //ukljucuje z bafer - za svaki piksel se pamti dubina
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc); //vezuje opengl kontekst za nit i prozor. pa se uvek postavlja pre crtanja i skida posle
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity(); //modelview matrica i resetujemo je

	double a = m_camAlpha * PI / 180, b = m_camBeta * PI / 180;
	gluLookAt(m_camDist * cos(a) * sin(b), 1.5 + m_camDist * sin(a), m_camDist * cos(a) * cos(b),
		0, 1.5, 0, //centar
		0, 1, 0); //up sto znaci da je y osa gore""

	DrawGrid(10, 10, 10, 10);
	DrawAxis(5);
	DrawFigure(m_angle);

	glFlush();
	SwapBuffers(pDC->m_hDC); //zamenjuje zadnji sa prednjim - tako se gogtov frejm pojavi odjednom bez treperenja.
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
	gluPerspective(45.0, (double)w / (double)h, 0.1, 100.0);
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

void CGLRenderer::DrawSphere(double r, int nSegAlpha, int nSegBeta)
{
	//alfa je od -90...90, a beta 0..360
	for (int i = 0; i < nSegAlpha; i++)
	{
		double a1 = -PI / 2 + PI * i / nSegAlpha;
		double a2 = -PI / 2 + PI * (i + 1) / nSegAlpha;
		glBegin(GL_QUAD_STRIP); //krecemo da crtamot rake cetvorougloa koje dele ivice
		for (int j = 0; j <= nSegBeta; j++)
		{
			double b = 2 * PI * j / nSegBeta;
			glVertex3d(r * cos(a1) * cos(b), r * sin(a1), r * cos(a1) * sin(b)); // gornje temne//zadaje jednot eme (tacku u 3D prostoru); d je tipa double - odatle ima 3f,2i itd
			glVertex3d(r * cos(a2) * cos(b), r * sin(a2), r * cos(a2) * sin(b)); //donje teme za svaki ugao kruga 
		}
		glEnd();
	}
}

void CGLRenderer::DrawCylinder(double h, double r1, double r2, int nSeg)
{
	//omotac
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= nSeg; i++)
	{
		double a = 2 * PI * i / nSeg;
		glVertex3d(r1 * cos(a), 0, r1 * sin(a));
		glVertex3d(r2 * cos(a), h, r2 * sin(a));
	}
	glEnd();

	//donja osnova
	glBegin(GL_TRIANGLE_FAN); //prvo teme je zajednicko, ostali ka okruizuju kao lepeza
	glVertex3d(0, 0, 0);
	for (int i = 0; i <= nSeg; i++)
	{
		double a = 2 * PI * i / nSeg;
		glVertex3d(r1 * cos(a), 0, r1 * sin(a));
	}
	glEnd();

	//gornja osnova
	glBegin(GL_TRIANGLE_FAN);
	glVertex3d(0, h, 0);
	for (int i = 0; i <= nSeg; i++)
	{
		double a = 2 * PI * i / nSeg;
		glVertex3d(r1 * cos(a), h, r1 * sin(a));
	}
	glEnd();
}

void CGLRenderer::DrawCone(double h, double r, int nSeg)
{
	//omotac
	glBegin(GL_TRIANGLE_FAN);
	glVertex3d(0, h, 0);
	for (int i = 0; i <= nSeg; i++)
	{
		double a = 2 * PI * i / nSeg;
		glVertex3d(r * cos(a), 0, r * sin(a));
	}
	glEnd();

	//osnova
	glBegin(GL_TRIANGLE_FAN);
	glVertex3d(0, 0, 0);
	for (int i = 0; i <= nSeg; i++)
	{
		double a = 2 * PI * i / nSeg;
		glVertex3d(r * cos(a), 0, r * sin(a));
	}
	glEnd();
}

void CGLRenderer::DrawAxis(double width)
{
	glBegin(GL_LINES); // svaki par temena je jedna duz 
	glColor3f(1, 0, 0); glVertex3d(0, 0, 0); glVertex3d(width, 0, 0);
	glColor3f(0, 1, 0); glVertex3d(0, 0, 0); glVertex3d(0, width, 0);
	glColor3f(0, 0, 1); glVertex3d(0, 0, 0); glVertex3d(0, 0, width);
	glEnd();
}

void CGLRenderer::DrawGrid(double width, double height, int nSegW, int nSegH)
{
	glColor3f(1, 1, 1);
	glBegin(GL_LINES);
	for (int i = 0; i <= nSegW; i++)
	{
		double x = -width / 2 + width * i / nSegW;
		glVertex3d(x, 0, -height / 2);
		glVertex3d(x, 0, height / 2);
	}
	for (int j = 0; j <= nSegH; j++)
	{
		double z = -height / 2 + height * j / nSegH;
		glVertex3d(-width / 2, 0, z);
		glVertex3d(width / 2, 0, z);
	}
	glEnd();
}

void CGLRenderer::DrawBall(double r, int color)
{
	switch (color)
	{
	case C_PURPLE: glColor3f(0.6f, 0.3f, 0.85f); break;
	case C_PINK: glColor3f(1.0f, 0.5f, 0.75f); break;
	case C_RED: glColor3f(0.9f, 0.2f, 0.2f); break;
	case C_BLUE: glColor3f(0.2f, 0.4f, 0.95f); break;
	case C_GREEN: glColor3f(0.2f, 0.75f, 0.3f); break;
	}
	DrawSphere(r, 20, 20);
}

void CGLRenderer::DrawBond(double len, int type, bool yellow)
{
	if (yellow) glColor3f(1.0f, 0.88f, 0.0f);
	else glColor3f(0.55f, 0.55f, 0.6f);

	if (type == SINGLE) DrawCylinder(len, 0.08, 0.08, 16);
	else DrawCone(len, 0.18, 16);
}

void CGLRenderer::DrawFigure(double angle)
{
	glPushMatrix(); //pamti sistem
	glTranslated(0, 1.75, 0); //pomera pocetak sistema duz lokalne y ose za 1.75
	DrawBall(0.5, C_PURPLE); //k1

	//odavde ide deo k1 - k7 - k8
	glPushMatrix();
	glRotated(180, 0, 1, 0); glRotated(105, 0, 0, 1); //okrece sistem oko lokalne y ose (menja ravan u kojoj ce se naginjati); naginje y osu
	DrawBond(1.75, SINGLE, false); //crtamo vezu od y0 do len=1.75
	glTranslated(0, 1.75, false); //idemo na kraj vez3
	DrawBall(0.2, C_GREEN); // k7 --- tj crtamo kuglicu u 000 novog sistema.
	glRotated(90, 0, 1, 0); glRotated(30, 0, 0, 1);
	DrawBond(1.25, SINGLE, false);
	glTranslated(0, 1.25, 0);
	DrawBall(0.35, C_PINK); //k8
	glPopMatrix(); //vraca sistem


	//sad k1 - k2 --- zuta veza i sve iza nje
	glPushMatrix();
	glRotated(90, 0, 1, 0); glRotated(60, 0, 0, 1);
	glRotated(angle, 0, 1, 0); // okretanje oko ose veze k1-k2
	DrawBond(2.0, SINGLE, true);
	glTranslated(0, 2.0, 0);
	DrawBall(0.3, C_PINK); //K2

	// k2 - k3 -k4
	glPushMatrix();
	glRotated(150, 0, 1, 0); glRotated(65, 0, 0, 1);
	DrawBond(1.5, CONE, false);
	glTranslated(0, 1.5, 0);
	DrawBall(0.25, C_RED); //K3
	DrawBond(1.25, SINGLE, false);                   // okret 0, otklon 0
	glTranslated(0, 1.25, 0);
	DrawBall(0.25, C_BLUE);                          // K4
	glPopMatrix();

	// K2 -> K5
	glPushMatrix();
	glRotated(30, 0, 1, 0); glRotated(95, 0, 0, 1);
	DrawBond(1.25, SINGLE, false);
	glTranslated(0, 1.25, 0);
	DrawBall(0.25, C_PURPLE);                        // K5
	glPopMatrix();

	// K2 -> K6
	glPushMatrix();
	glRotated(270, 0, 1, 0); glRotated(95, 0, 0, 1);
	DrawBond(1.25, SINGLE, false);
	glTranslated(0, 1.25, 0);
	DrawBall(0.3, C_RED);                            // K6
	glPopMatrix();

	glPopMatrix(); // kraj K1->K2
	glPopMatrix(); // kraj K1
}

void CGLRenderer::OnKeyDown(UINT nChar)
{
	switch (nChar)
	{
	case 'O': m_angle += 10; break;
	case 'P': m_angle -= 10; break;
	case VK_LEFT:  m_camBeta -= 5; break;
	case VK_RIGHT: m_camBeta += 5; break;
	case VK_UP:    if (m_camAlpha < 85)  m_camAlpha += 5; break;
	case VK_DOWN:  if (m_camAlpha > -85) m_camAlpha -= 5; break;
	case VK_ADD:      case VK_OEM_PLUS:  m_camDist -= 0.5; break;
	case VK_SUBTRACT: case VK_OEM_MINUS: m_camDist += 0.5; break;
	}
}