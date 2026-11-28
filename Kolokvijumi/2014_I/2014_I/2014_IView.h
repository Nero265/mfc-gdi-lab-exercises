
// 2014_IView.h : interface of the CMy2014IView class
//

#pragma once
#include "DImage.h"

class CMy2014IView : public CView
{
protected: // create from serialization only
	CMy2014IView() noexcept;
	DECLARE_DYNCREATE(CMy2014IView)

// Attributes
public:
	CMy2014IDoc* GetDocument() const;

// Operations
public:
	void DrawGround(CDC* pDC, float angle);
	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);

	void DrawCar(CDC* pDC, int x, int y, int w, int h, float
		angle);
	void DrawWheel(CDC* pDC, int x, int y, int r, float angle);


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
	virtual ~CMy2014IView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	DImage *m_pWheel;
	float m_angle;
	HENHMETAFILE m_met;
	float m_hPos;

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};

#ifndef _DEBUG  // debug version in 2014_IView.cpp
inline CMy2014IDoc* CMy2014IView::GetDocument() const
   { return reinterpret_cast<CMy2014IDoc*>(m_pDocument); }
#endif

