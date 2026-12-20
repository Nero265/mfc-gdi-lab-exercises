#pragma once

class CGLRenderer
{
public:
	CGLRenderer(void);
	virtual ~CGLRenderer(void);
		
	bool CreateGLContext(CDC* pDC);			// kreira OpenGL Rendering Context
	void PrepareScene(CDC* pDC);			// inicijalizuje scenu,
	void Reshape(CDC* pDC, int w, int h);	// kod koji treba da se izvrsi svaki put kada se promeni velicina prozora ili pogleda i
	void DrawScene(CDC* pDC);				// iscrtava scenu
	void DestroyScene(CDC* pDC);			// dealocira resurse alocirane u drugim funkcijama ove klase,

	bool m_bNormals; //prikaz normala veze
	bool m_bLight[3]; // R,G,B pozicioni izvori

	float m_yaw, m_pitch, m_dist;

protected:
	HGLRC	 m_hrc; //OpenGL Rendering Context 

	void DrawWall(float size, int n);
	void DrawBox(float w, float h, float d);
	void DrawRoom();
	void DrawPedestal();
	void DrawVase(bool bNormals);
	void SetupLights();
};
