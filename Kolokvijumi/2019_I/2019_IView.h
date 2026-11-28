
// 2019_IView.h : interface of the CMy2019IView class
//

#pragma once
#include "DImage.h"

class CMy2019IView : public CView
{
protected: // create from serialization only
	CMy2019IView() noexcept;
	DECLARE_DYNCREATE(CMy2019IView)

// Attributes
public:
	CMy2019IDoc* GetDocument() const;

// Operations
public:
	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);
	void DrawImgTransparent(CDC* pDC, DImage* pImage);

	void DrawArm1(CDC* pDC);
	void DrawArm2(CDC* pDC);
	void DrawLeg1(CDC* pDC);
	void DrawLeg2(CDC* pDC);
	void DrawTransformers(CDC* pDC);
	void DrawBody1(CDC* pDC);

	void DrawBackground(CDC* pDC, CRect rc);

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
	virtual ~CMy2019IView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	float m_alphaA1, m_alphaA2, m_alphaL1, m_alphaL2, m_alphaB1= 0.0f;
	DImage* m_pArm1, *m_pArm2, *m_pLeg1, *m_pLeg2, *m_pBody;
	DImage* m_pBackground;

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in 2019_IView.cpp
inline CMy2019IDoc* CMy2019IView::GetDocument() const
   { return reinterpret_cast<CMy2019IDoc*>(m_pDocument); }
#endif

