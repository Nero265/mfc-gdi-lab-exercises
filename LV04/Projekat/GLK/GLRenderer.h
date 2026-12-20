#pragma once
#define PI 3.14159265358979
enum BondType { SINGLE, CONE};
enum BallColor { C_PINK, C_CYAN, C_RED, C_GREEN, C_WHITE, C_PURPLE }; class CGLRenderer
{
public:
	CGLRenderer(void);
	virtual ~CGLRenderer(void);
		
	bool CreateGLContext(CDC* pDC);			// kreira OpenGL Rendering Context
	void PrepareScene(CDC* pDC);			// inicijalizuje scenu,
	void Reshape(CDC* pDC, int w, int h);	// kod koji treba da se izvrsi svaki put kada se promeni velicina prozora ili pogleda i
	void DrawScene(CDC* pDC);				// iscrtava scenu
	void DestroyScene(CDC* pDC);			// dealocira resurse alocirane u drugim funkcijama ove klase,

	void DrawSphere(double r, int nSegAlpha, int nSegBeta);
	void DrawCylinder(double h, double r1, double r2, int nSeg);
	void DrawCone(double h, double r, int nSeg);
	void DrawAxis(double width);
	void DrawGrid(double width, double height, int nSegW, int nSegH);
	void DrawBall(double r, int color);
	void DrawBond(double len, int type, bool yellow);
	void DrawFigure(double angle);
	void OnKeyDown(UINT nChar);

protected:
	HGLRC	 m_hrc; //OpenGL Rendering Context 
	
	double m_angle = 0; //ugao zutog dela
	double m_camAlpha = 25; //elevacija kamere
	double m_camBeta = 35; //azimut
	double m_camDist = 12; // udaljenost
};
