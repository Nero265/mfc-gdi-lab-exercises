
// IND_19546View.h : interface of the CIND19546View class
//

#pragma once
#include "DImage.h"

class CIND19546View : public CView
{
protected: // create from serialization only
	CIND19546View() noexcept;
	DECLARE_DYNCREATE(CIND19546View)

// Attributes
public:
	CIND19546Doc* GetDocument() const;

// Operations

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CIND19546View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	static const int PIECE_COUNT = 9;
	static const int BLUE_PIECE = 4; //indeks

	DImage m_img[PIECE_COUNT];
	float m_blueX;
	float m_blueY;

	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Mirror(CDC* pDC, bool mx, bool my, bool rightMultiply);

	void DrawGrid(CDC* pDC);

	void LoadImages();
	void FilterBitmap(CBitmap& bmp, COLORREF bgColor, bool isBlue);

	// Iscrtavanje jednog dela slagalice (transparentno, sa transformacijama); angle je u STEPENIMA
	void DrawPuzzlePiece(CDC* pDC, DImage* img, float x, float y, float angle, float sx, float sy, bool mx, bool my);

	// Filtriranje piksela slike
	void FilterGray(DImage* img);   // siva nijansa: gr = 64 + (R+G+B)/3
	void FilterBlue(DImage* img);   // samo plava komponenta = ista nijansa (drugacije obojen deo)

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in IND_19546View.cpp
inline CIND19546Doc* CIND19546View::GetDocument() const
   { return reinterpret_cast<CIND19546Doc*>(m_pDocument); }
#endif

